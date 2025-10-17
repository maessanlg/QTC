
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <stdint.h>


#include "qtree.h"
#include "filtrage.h"
#include "pixmap.h"
#include "gestion.h"

extern unsigned long qtaille(int hauteur){

    unsigned long noeuds = 0, quatre_puis = 1 ;
    for (; hauteur >= 0 ; hauteur -- ){
        noeuds += quatre_puis;
        quatre_puis *= 4; 
    }

    return noeuds;
}


static int sum(const Qtree* const qtree, unsigned long index){
    int s = qtree->noeuds[index*4+1].moyenne;
    for (int i = 2; i <= 4; i++){
        Cellule noeud = qtree->noeuds[index*4+i];
        s += noeud.moyenne ;
    }
    return s;
}

static unsigned char av(int sum){
    return sum / 4;
}

static unsigned char erreur(int sum){
    return (sum) % 4;
}

/**
 * @brief Un noeud est uniforme récursivement : cette fonction n'est pas récursive car elle est urilisané dans un construction ascendante
 * 
 * @param qtree 
 * @param index 
 * @return char 
 */
static char est_uniforme(const Qtree* const qtree, unsigned long index){
    uint8_t moy = qtree->noeuds[index*4+1].moyenne;
    for (int i = 1; i <= 4; i++){
        Cellule noeud = qtree->noeuds[index*4+i];
        if (!(noeud.moyenne == moy && noeud.marqueur))
            return 0;
    }
    return 1;
}

extern void set_cell(Cellule* cell, unsigned char moyenne, unsigned char erreur, unsigned char uniformite, int est_init){

    cell->moyenne = moyenne;
    cell->erreur = erreur;
    cell->marqueur = uniformite;
    cell->est_init = est_init;
}


/**
 * @brief Calcule la position de l'enfant de i, en fonction de sa position dans sa fraterie.
 * Cette fonction est primordiale dans le respect de la construction circulaire du qtree.
 * Elle permet de positionner un index vers chaque pixel du pixmap pour le faire correspondre à un noeud du qtree.
 * 
 * 1 | 2
 * -----   <=>  1 | 2 | 3 | 4
 * 4 | 3
 *
 * @param i_child 
 * @param dim dimention du pixmap : permet de trouver le bon pixel.
 * @param dim_prime 4^(niveau courant)
 * @return unsigned long 
 */
static unsigned long get_pos_child(int i_child, unsigned long dim, unsigned long dim_prime){
    switch (i_child){
        /* premier enfant : premier indice du sous carré du carré de taille dim_prime */ 
        case 1 : return 0;
        /* deuxime enfant : premier indice du 2eme sous carré du carré de taille dim_prime*/
        case 2 : return dim_prime;
        /* troisieme enfant : premier indice du 3eme sous carré du carré de taille dim_prime*/
        case 3 : return (dim + 1) * dim_prime;
        /* quatrieme enfant : premier indice du 4eme sous carré du carré de taille dim_prime*/
        case 4 : return dim * dim_prime;
        default : exit(EXIT_FAILURE); // on ne doit pas arriver ici ?!
    }
}

extern unsigned int set_noeud_interne(const Qtree* const qtree, unsigned long i){
    int som = 0;
    unsigned char moy, err, marqueur = 0;
    som = sum(qtree, i);
    moy = av(som);
    if (!(err = erreur(som)))
        marqueur = est_uniforme(qtree, i);
    set_cell(&qtree->noeuds[i], moy, err, marqueur, 1);
    return som;
}

/**
 * @brief Remplit un noeud en commenceant par ses enfants. Les champs *variances est actuallisé à chaque variance calculée
 * Symetrique de remplit_pixmap
 * @param qtree 
 * @param pixmap 
 * @param dim_prime dimension / (2^niveau courant)
 * @param i L'indice d'un noeud
 * @param i_pix indice d'un pixel conformément au schéma de la consigne
 * @param variances 
 */
static void remplit_qtree(Qtree* qtree, const Pixmap* pixmap, unsigned long dim_prime, unsigned long i, unsigned long i_pix, Variances* variances) {
    assert (i < qtree->taille);

    double variance;
    unsigned long pos_enfant;
    double moyenne;

    /* feuille */
    if ( dim_prime == 0 ){
        /* initialise le noeud */
        set_cell(&qtree->noeuds[i], pixmap->tab[i_pix], 0, 1, 1); 
        /* une fuille est uniforme donc de variance nulle */
        qtree->noeuds[i].var = 0;

        return;
    }
    /* noeud interne */
    /* pour chaque enfant du noeud : construction */
    for (int j = 1; j <= 4 ; j++){
        /* au fur et à mesure des appels : (((i_pix + pos_enfant) + pos_enfant) + pos_enfant).. répété hauteur fois. -> donne un i_pix final correspondant à la feuille   */
        pos_enfant = get_pos_child(j, pixmap->dimension, dim_prime);
        /* on divise dim_prime par 2 pour rentrer dans un sous carré du carré courant. Le "carré courant" correspond à un bloc de taille dim_prime² dans l'image */
        remplit_qtree(qtree, pixmap, dim_prime/2, i * 4 + j, i_pix + pos_enfant, variances);     // (dim_prime/2 * get_pos_child(j))   
    }

    /* apres avoir construit les enfants de noeud : on initialise noeud */
    moyenne = set_noeud_interne(qtree, i) / 4.;
    /* calcule de la variance de noeud */
    variance = calcule_var(moyenne, qtree->noeuds + i * 4 + 1) / 4;
    /* actualisation de medvar et maxvar */
    set_variances(variances, variance);
    /* initilisation de la variance du noeud */
    qtree->noeuds[i].var = variance;
}

extern int alloue_qtree(Qtree* qtree, unsigned long hauteur){
    qtree->hauteur = hauteur ; // jsp si c'est log 4 ou log 2
    qtree->taille = qtaille(qtree->hauteur);
    qtree->noeuds = calloc(qtree->taille + 1, sizeof(Cellule));

    if (!qtree->noeuds){
        printf("erreur d'alloc\n");
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Allocation de %lld noeuds dans un tas quaternaire d'adresse %p : fait\n", qtree->taille, qtree->noeuds);

    return 1;   
}

extern void libere_qtree(Qtree* qtree){
    if (est_verbeux()) fprintf(stdout, "Libération de l'espace de stockage (%p) du tas quaternaire\n", qtree->noeuds);
    free(qtree->noeuds);
    qtree->noeuds = NULL;
    qtree->hauteur = 0;
    qtree->taille = 0;
}


extern int pixmap_2_qtree(Qtree* qtree, const Pixmap* pixmap, Variances* variances){
    if (est_verbeux()) fprintf(stdout, "\n---CONSTRUCTION QTREE---\n");
    if (!alloue_qtree(qtree, log(pixmap->dimension)/log(2)))
        return 0;

    remplit_qtree(qtree, pixmap, pixmap->dimension / 2, 0, 0, variances);



    return 1;
}


/**
 * [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17]
 * 
 * 0
 * |_1                                                        2                                                         3                                                          4
 *   |_5             6             7             8            |_9             10            11            12            |_13            14            15            16             |_17              18            19             20
 *     |_21 22 23 24 |_25 26 27 28 |_29 30 31 32 |_33 34 35 36  |_37 38 39 40 |_41 42 43 44 |_45 46 47 48 |_49 50 51 52   |_53 54 55 56  |_57 58 59 60 |_61 62 63 64 |_65 66 67 68   |_69 70 71 72   |_73 74 75 76  |_77 78 79 80 |_81 82 83 84 
 *
 *
 * parent[i] = 
 * 
 * 
 * 
 * 
 */

/**
 * @brief remplit un pixel de pixmap en parcourant le qtree : commence par la racine et positionne i_pix afin d'arriver à la position feuille correspondante à pixel
 * Symetrique de remplit_qtree sans la partie variance
 * @param qtree 
 * @param pixmap 
 * @param dim_prime dimension / (2^niveau courant)
 * @param i L'indice d'un noeud
 * @param i_pix indice d'un pixel conformément au schéma de la consigne
 */
static void remplit_pixmap(const Qtree* qtree, Pixmap* const pixmap, unsigned long dim_prime, unsigned long i, unsigned long i_pix) {
    assert (i < qtree->taille);

    /* feuille */
    if ( dim_prime == 0 ){
        pixmap->tab[i_pix] = qtree->noeuds[i].moyenne; 
        return;
    }

    /* enfant de noeud */
    for (int j = 1; j <= 4 ; j++){
        /* positionne les i_pix */
        unsigned long pos_enfant = get_pos_child(j, pixmap->dimension, dim_prime);
        remplit_pixmap(qtree, pixmap, dim_prime/2, i * 4 + j, i_pix + pos_enfant);     // (dim_prime/2 * get_pos_child(j))
    }
}


extern int qtree_2_pixmap(Pixmap* const pixmap, const Qtree* const qtree){
    assert(!pixmap->tab);
    if (est_verbeux()) fprintf(stdout, "\n---CONSTRUCTION PIXMAP---\n");

    if (!alloue_pixmap(pixmap)){
        printf("echec\n");
        return 0;
    }

    remplit_pixmap(qtree, pixmap, pixmap->dimension / 2, 0, 0);


    return 1;
}


extern int is_noeud_interne(const Qtree* const qtree, const Cellule* const noeud){
    unsigned long i_enfant = (unsigned long)(noeud - qtree->noeuds) * 4 + 1;
    return 0 <= i_enfant && i_enfant < qtree->taille;
}
