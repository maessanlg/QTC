

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <time.h>


#include "compression.h"
#include "qtree.h"
#include "bitstream.h"
#include "gestion.h"

/**
 * @brief Calcule la taille maximale du buffer qtc : elle correspond au pire cas de compression
 * 
 * @param hauteur Nombre de niveau de l'arbre 
 * @return unsigned long Nombre d'octet 
 */
static unsigned long max_size_buffer_qtc(unsigned long hauteur){
    unsigned long quatre_puissance_hauteur = 1;
    unsigned long somme_interne_ecrit = 1;
    unsigned long somme_interne_interpole = 0;
    unsigned long somme_feuilles = 0;


    for (unsigned long puissance4 = 1; puissance4 < hauteur ; puissance4++){
        somme_interne_interpole += quatre_puissance_hauteur;
        somme_interne_ecrit += quatre_puissance_hauteur * 4 - quatre_puissance_hauteur;
        quatre_puissance_hauteur *= 4;
    } 
    somme_feuilles = quatre_puissance_hauteur * 4 - quatre_puissance_hauteur;
    
    return ( 11 * somme_interne_ecrit + 8 * somme_feuilles + 3 * somme_interne_interpole ) / 8 + 1; 
}

/**
 * @brief Fonction qui remplace les valeurs de tous les noeuds déscendants de i par une nouvelle valeur commune
 * Cette fonction ets récursive par facilité mais pourrait être itérative, en calculant i_enfant en fonction du niveau
 * @param qtree L'adresse du qtree dont on traite les noeuds
 * @param index Indexe du noeud dont on modifie les enfants
 * @param new La cellule qui remplace le contenu des descendants de noeuds[index]
 */
static void set_children(Qtree* qtree, unsigned long index, Cellule new){

    unsigned long i_enfant = index * 4 + 1;
    /* index est une feuille */
    if (i_enfant >= qtree->taille)
        return;

    for (int enfant = 0; enfant < 4 ; enfant++, i_enfant++){
        /* on remplace cellule courante par new */
        set_cell(&(qtree->noeuds[i_enfant]), new.moyenne, 0, new.marqueur, new.est_init);
        /* set_children jusqu'aux feuilles */
        set_children(qtree, i_enfant , new);
    }
}

static void set_children_if_uniform(Cellule* noeud, Qtree* qtree, Cellule new){
    
    if (!noeud->marqueur)
        return;

    unsigned long index = noeud - qtree->noeuds;
    set_children(qtree, index, new);
}


/**
 * @brief Cette fonction témoigne de la symetrie du codage et du décodage
 * 
 * @param curr Adresse de BitStream lecture ou bien ecriture
 * @param noeud Adresse de la cellule à ecrire ou bien à lire
 * @param qtree Adresse du qtree
 * @param new Adresse de la valeur de la nouvelle cellule
 * @param interprete Adresse d'un fonction de lecture ou d'ecriture
 * @return unsigned long 
 */
static unsigned long interprete_noeud(BitStream* curr, Cellule* noeud, Qtree* qtree, Cellule *new, unsigned long(*interprete)(BitStream*, Cellule*)){
    unsigned long size = interprete(curr, noeud);
    set_children_if_uniform(noeud, qtree, *new);
    return size;
}

/**
 * @brief Met le flag est_init à 0
 * 
 * @param noeud Adresse du noeud dont on décative le flag 
 */
static void desinit_noeud(Cellule* noeud){
    noeud->est_init = 0;
}

/**
 * @brief Cette fonction ecrit le qtree dans un bitstream
 * 
 * @param curr Adresse du bistream dest
 * @param qtree Adresse du qtree source
 * @return unsigned long Nombres de bits ecrit dans le bitstream
 */
static unsigned long vide_qtree(BitStream* curr, Qtree* qtree){
    Cellule* noeud = qtree->noeuds;
    unsigned long long write = 0;
    unsigned long i = 0;

    desinit_noeud(noeud);
    write += interprete_noeud(curr, noeud, qtree, noeud, push_noeud);

    for (i = 1, noeud+=1 ; noeud < qtree->noeuds + qtree->taille ; i++, noeud++){
        if (!noeud->est_init)
            continue;
        
        desinit_noeud(noeud);
        /* 3 premiers noeud */
        if (i % 4){  
            write +=  push_pixel(curr, noeud);
        }

        if (is_noeud_interne(qtree, noeud)){
            write += push_flags(curr, noeud);
            set_children_if_uniform(noeud, qtree, *noeud); 
        } 
    }
    return write;
}

/**
 * @brief Ecrit tout le qtree dans un buffer destinataire
 * 
 * @param qtree Adresse du qtree source
 * @param dest Adresse du buffer dest
 * @return unsigned long 
 */
static unsigned long push_all(Qtree* qtree, uchar* dest){
    assert(qtree);

    BitStream curr = { dest, 8 };
    unsigned long write = vide_qtree(&curr, qtree);

    return write + curr.capa;
}

/**
 * @brief Ecrit l'en-tête du fichier qtc
 * 
 * @param out 
 * @param rate 
 * @param hauteur 
 */
static void right_entete(FILE* out, float rate, unsigned long hauteur){

    time_t now;

    time(&now);
    fprintf(out, "Q1\n# %s# compression rate %5.2f%%\n", ctime(&now), rate);
    fputc(hauteur, out);
}

/**
 * @brief 
 * 
 * @param out 
 * @param qtree 
 * @return int 
 */
extern int qtree_2_qtc(FILE *out, Qtree* qtree){
    assert(out);
    if (est_verbeux()) fprintf(stdout, "\n---ECRITURE QTC---\n");
    
    unsigned long buffer_size = max_size_buffer_qtc(qtree->hauteur);
    /* Buffer destinataire dans lequel on ecrit les données du qtree */
    uchar* dest = (uchar*)calloc(buffer_size, sizeof(char)); 
    if (!dest){
        perror("errur d'alloc de la dest");
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Allocation de %ld octets dans %p pour le décodage : fait\n", buffer_size, dest);

    unsigned long size = push_all(qtree, dest);
    /* nombre d'octets ecrits */
    unsigned long bytes = size / 8;
    /* calcule du taux de compression */
    float rate = size * 100 / (powf(4, qtree->hauteur) * 8);
    /* ecriture de l'en-tête */
    right_entete(out, rate, qtree->hauteur);
    /* ecriture du buffer dans le fichier out */
    if (fwrite(dest, sizeof(uchar), bytes, out) != bytes){
        perror("erreur d'ecriture du quadtree");
        free(dest);
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Ecriture dans le fichier qtc : fait\n\tAttendus : %-15ld | Ecrits : %-15ld\n", bytes, bytes);

    if (est_verbeux()) fprintf(stdout, "Libération du buffer de lecture (%p) du decodeur\n", dest);
    free(dest);
    return 1;
}

/**
 * @brief Cette fonction vérifie que l'en-tête est bien formatée.
 * 
 * @param in Adresse d'un fichier qtc
 * @return int En cas de réuissite : hauteur de l'arbre, en cas d'echec -1
 */
static int skip_entete(FILE *in){
    unsigned int hauteur = 0;
    
    char format[4] = {0};
    if (fread(format, sizeof(char), 3, in) != 3 || strcmp("Q1\n", format)){
        perror("fichier qtc mal formaté\n");
        return -1 ; 
    }
    unsigned char c;
    while ((hauteur = fgetc(in)) == '#'){
        while((c = fgetc(in))!= '\n');
    }
    return hauteur;
}

/**
 * @brief Fonction d'interpolation du 4eme enfant qui n'est pas ecrit
 * 
 * @param qtree 
 * @param index Induce du noued à interpoler
 */
static void interpole_moyenne(Qtree* qtree, unsigned long index){
    
    if (qtree->noeuds[index].marqueur)
        return;
    unsigned long i_parent = (index - 4)/4;

    unsigned int moyenne = 4 * qtree->noeuds[i_parent].moyenne + qtree->noeuds[i_parent].erreur;

    for (int frere = 1; frere < 4 ; frere++){
        moyenne -= qtree->noeuds[index - frere].moyenne;
    }
    qtree->noeuds[index].moyenne = moyenne;
}

/**
 * @brief Symetrique de vide qtree
 * 
 * @param curr 
 * @param qtree 
 * @return unsigned long long 
 */
static unsigned long long remplit_qtree(BitStream* curr, Qtree* qtree) {

    Cellule* noeud = qtree->noeuds;
    unsigned long long read = 0;
    unsigned long i = 0;

    /* la racine est compté à part pour ne pas ajt de test superflu dans la boucle */
    noeud->est_init = 1;
    read += interprete_noeud(curr, noeud, qtree, noeud, pull_noeud);

    for (i = 1, noeud+=1 ; noeud < qtree->noeuds + qtree->taille ; i++, noeud++){
        if (noeud->est_init)
            continue;
        
        noeud->est_init = 1;
        /* 3 premiers noeud */
        if (i % 4){  
            read +=  pull_moyenne(noeud, curr);
        }
        /* le suivant */
        else {
            interpole_moyenne(qtree, i);
        }
        /* ajout de l'erreur et si nécessaire de l'uniformité */
        if (is_noeud_interne(qtree, noeud)){
            read += pull_flag(noeud, curr);
            set_children_if_uniform(noeud, qtree, *noeud); 
        } 
    }
    return read;
}



extern int qtc_2_qtree(Qtree* qtree, FILE *in){
    if (est_verbeux()) fprintf(stdout, "\n---LECTURE QTC---\n");

    unsigned char *src = NULL;
    unsigned long hauteur = skip_entete(in);
    unsigned long buffer_size = max_size_buffer_qtc(hauteur) ; 
    if (hauteur == -1)
        return 0;

    if (!alloue_qtree(qtree, hauteur))
        return 0;

    src = (unsigned char*)calloc(buffer_size, sizeof(char));
    BitStream curr = { src, 8 };

    if (!curr.ptr){
        libere_qtree(qtree);
        printf("erreur d'alloc ptr\n");
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Allocation de %ld octets dans %p pour l'encodage : fait\n", buffer_size, src);

    unsigned long taille;
    if ( !(taille = fread(src, sizeof(char), buffer_size ,in)) ) {
        libere_qtree(qtree);
        free(src);
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Lecture du fichier qtc : fait\n\tObtenu : %-15ld\n", taille);

    remplit_qtree(&curr, qtree);
    if (est_verbeux()) fprintf(stdout, "Construction du tas\nLibération du buffer de lecture (%p) du décodeur\n", src);
    free(src);
    return 1;
}

