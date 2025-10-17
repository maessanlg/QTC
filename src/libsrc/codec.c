#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include <math.h>


#include "codec.h"
#include "pixmap.h"
#include "qtree.h"
#include "compression.h"
#include "filtrage.h"
#include "segmentation.h"
#include "gestion.h"


/**
 * faire lib
 * message verbeux
 */

/**
 * @brief 
 * Cette fonction est appelée si le décodage et/ou l'édition de la grille de segmentation sont demandés
 * @param qtree 
 * @param name_pgm 
 * @param in_4_comment 
 * @return int 
 */
static int qtree_2_pgm(Qtree* qtree, char* name_pgm, FILE* in_4_comment){
    Pixmap pixmap = {0};
    pixmap.dimension = pow(2, qtree->hauteur);
    FILE* out;

    if (!qtree_2_pixmap(&pixmap, qtree)){
        perror("qtree_2_pixmap erreur\n");
        return 0;
    }

    out = fopen(name_pgm, "wb"); 
    if (!out){
        fprintf(stderr, "erreur lors de l'ouverture de %s\n", name_pgm);
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Ouverture du fichier %s à l'adresse %p : fait\n", name_pgm, out);
    if (!ecrit_entete(out, pixmap.dimension, in_4_comment)){
        perror("erreur lors de l'ecriture de l'entete\n");
        return 0;
    }
    if (!pixmap_2_pgm(out, &pixmap)){
        libere_pixmap(&pixmap);
        fprintf(stderr, "erreur lors de la traduction de pixmap vers %s\n", name_pgm);
        fclose(out);
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Ecriture du pgm : fait\n");

    libere_pixmap(&pixmap);

    if (est_verbeux()) fprintf(stdout, "Fermeture du fichier à l'adresse %p\n", out);
    if (fclose(out) == EOF){
        fprintf(stderr, "erreur lors de la fermetur de %s\n", name_pgm);
        return 0;
    }

    return 1;
}



static int edit_grille(Qtree* qtree, char* name_out, FILE* in_4_comment){
    if (est_verbeux()) fprintf(stdout, "\n++++edition de la grille de segmentation++++\n");

    char grille_name[100] = {0};

    change_suffix_prefix(grille_name, name_out, "PGM/", "_g.pgm");

    edit_qtree_segmentation(qtree);

    return qtree_2_pgm(qtree, grille_name, in_4_comment);
}


int encode(char* name_file_in, char* name_file_out){
    if (est_verbeux()) fprintf(stdout, "\n*********ENCODE*********\n");

    char name_qtc[100] = "QTC/out.qtc";
    name_file_out = (name_file_out) ? name_file_out : name_qtc;

    FILE *in, *qtcout;
    Pixmap pixmap = {0};
    Qtree qtree = {0};
    Variances variances = {0};

    in = fopen(name_file_in, "rb"); 
    if (!in){
        fprintf(stderr, "erreur lors de l'ouverture de %s\n", name_file_in);
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Ouverture du fichier %s à l'adresse %p : fait\n", name_file_in, in);

    if (!pgm_2_pixmap(in, &pixmap)){
        fprintf(stderr, "erreur lors de la traduction de %s en pixmap\n", name_file_in);
        fclose(in);
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Lecture du fichier pgm : fait\n");
    
    if (est_verbeux())fprintf(stdout, "Fermeture du fichier à l'adresse %p\n", in);
    if (fclose(in) == EOF){ // jsp quoi mettre comme condition...
        libere_pixmap(&pixmap);
        fprintf(stderr, "erreur lors de la fermeture de %s\n", name_file_in);
        return 0;
    }
    
    if (!pixmap_2_qtree(&qtree, &pixmap, &variances)){
        perror("pixmap_2_qtree echec\n");
        return 0;
    }    
    if (est_verbeux())fprintf(stdout, "Construction du qtree : fait\n");
    
    libere_pixmap(&pixmap);
    
    if (!(qtcout = fopen(name_file_out, "wb+"))){
        fprintf(stderr, "erreur lors de l'ouverture du fichier de sortie '%s'\n", name_file_out);
        return 0;
    }
    if (est_verbeux())fprintf(stdout, "Ouverture du fichier %s à l'adresse %p : fait\n", name_file_out, qtcout);
    
    filtrage(&qtree, &variances, get_alpha());

    if (!qtree_2_qtc(qtcout, &qtree)){
        perror("qtree_2_qtc echec\n");
        return 0;
    }
    if (est_verbeux())fprintf(stdout, "Ecriture du qtc : fait\n");

    if (is_segmentation()) {
        if (!edit_grille(&qtree, name_file_out, qtcout)){
            perror("ca s'est mal passé\n");
            return 0; 
        } 
        if (est_verbeux())fprintf(stdout, "Edition de la grille de segmentation : fait\n");
    }

    if (est_verbeux())fprintf(stdout, "Fermeture du fichier à l'adresse %p\n", qtcout);
    fclose(qtcout);
    libere_qtree(&qtree);

    return 1;
}

int decode(char* name_file_in, char* name_file_out){

    char name_pgm[100] = "PGM/out.pgm";
    name_file_out = (name_file_out) ? name_file_out : name_pgm;
    Qtree qtree = {0};
    FILE *qtcin;

    if (est_verbeux()) fprintf(stdout, "\n*********DECODE*********\n");

    qtcin = fopen(name_file_in, "rb");

    if (!qtcin){
        fprintf(stderr, "impossible d'ouvrir le fichier '%s'\n", name_file_in);
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Ouverture du fichier %s à l'adresse %p : fait\n", name_file_in, qtcin);

    if (!qtc_2_qtree(&qtree, qtcin)){
        perror("qtc vers qtree echec");
        fclose (qtcin);
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Construction de l'arbre : fait\n");
    if (!qtree_2_pgm(&qtree, name_file_out, qtcin)){
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Ecriture du fichier pgm : fait\n");

    if (is_segmentation()) {
        if (!edit_grille(&qtree, name_file_out, qtcin)){
            perror("ca s'est mal passé");
            return 0; 
        } 
        if (est_verbeux())fprintf(stdout, "Edition de la grille de segmentation : fait\n");
    }
    if (est_verbeux())fprintf(stdout, "Fermeture du fichier à l'adresse %p\n", qtcin);
    fclose(qtcin);
    libere_qtree(&qtree);
    return 1;
}
