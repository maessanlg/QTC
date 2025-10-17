/**
 * @file pixmap.c
 * @author 
 * @brief Transforme un fchier pgm en pixmap ou inversement
 * @version 0.1
 * @date 2025-01-13
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <time.h>

#include "pixmap.h"
#include "gestion.h"




extern int alloue_pixmap(Pixmap* const pixmap){
    unsigned long dimension = pixmap->dimension; 
    if ( !(pixmap->tab = (unsigned char*) calloc((dimension * dimension  + 1), sizeof(char unsigned)))){
        perror("bye\n");
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Allocation de %ld octets dans %p pour la gestion du fichier pgm : fait\n", dimension * dimension  + 1, pixmap->tab);
    return 1;
}


/**
* @brief Traduit les données d'un fichier pgm (cad sa dimention car la profondeur est toujour la même, 255)
* 
* @param in Un pointeur vers le fichier pgm
* @param pixmap L'adresse du pixmap qui va contenir la dimension lue
* @return int 1 en cas de succes | 0 en cas d'erreur
*/
static int traduit_entete(FILE *in, Pixmap* pixmap){
    int profondeur = 0;
    char s1, s2, s3;
    unsigned long *dimension = &(pixmap->dimension), dim2;
    char format[3] = {0};
    if (fread(format, sizeof(char), 3, in) != 3 || strcmp("P5\n", format)){
        perror("mauavais format pgm\n");
        return 0 ; 
    }
    while (fgetc(in) == '#') {
        if (EOF == fscanf(in, "%*[^\n]\n"))return 0;
    }
    fseek(in, -1, SEEK_CUR);
    if (6 !=fscanf(in, "%ld%[ \n\t]%ld%[ \n\t]%d%[ \n\t]", dimension, &s1, &dim2, &s2, &profondeur, &s3)){
        perror("fichier mal formaté");
        return 0;
    }
    if (dim2 != *dimension){
        perror("Seul les images carrées sont accéptées");
        return 0;
    }
    if (est_verbeux()) fprintf(stdout, "Dimention du pgm : %ld\nLecture de l'entête pgm : fait\n", *dimension);
    return 1;
}

extern void libere_pixmap(Pixmap* const pixmap){
    if (est_verbeux()) fprintf(stdout, "Libération de l'espace de stockage (%p) des pixels pgm\n", pixmap->tab);
    free(pixmap->tab);
    pixmap->tab = NULL;
    pixmap->dimension = 0;
}


extern int pgm_2_pixmap(FILE *in, Pixmap* pixmap){
    if (est_verbeux()) fprintf(stdout, "\n-------LECTURE PGM-------\n");

    if (!traduit_entete(in, pixmap)){
        perror("erreur lors de la leture de l'entete pgm\n");
        return 0;
    }


    unsigned long dimension = pixmap->dimension;
    unsigned long taille = dimension * dimension;
    unsigned long c = 0;

    if (!alloue_pixmap(pixmap)){
        return 0;
    }
    c = fread(pixmap->tab, sizeof(unsigned char), taille, in);

    if (c != taille ){
        perror("erreur lors de la lecture du corps pixmap");
        libere_pixmap(pixmap);
        return 0;
    }
    

    if (est_verbeux()) fprintf(stdout, "Lecture des pixels pgm : fait\n\tAttendus : %-15ld | Obtenu : %-15ld\n", taille, c);

    return 1;
}


extern int ecrit_entete(FILE *out, unsigned long dimension, FILE* in_4_comment){

    time_t now;time(&now);
    unsigned char c = 0;
    if (3 != fwrite("P5\n", sizeof(char), 3, out)){
        perror("Echec de l'ecriture du P5");
        return 0;
    }
    if (fseek(in_4_comment, strlen("Q1\n"), SEEK_SET)) {perror("Erreur dans le fseek\n");  return 0;}
    if (fgetc(in_4_comment) == '#'){
        char chaine[] = "# Date de compression : "; 
        size_t taille = strlen(chaine);
        if (taille != fwrite(chaine, sizeof(char), taille, out)){perror("Echec lors de l'écriture des commentaires\n");return 0;}
        while((c = fgetc(in_4_comment)) != '\n')
            fputc(c, out);
    }
    if (0 > fprintf(out, "\n# Date de decompression : %s", ctime(&now))
     || 0 > fprintf(out, "%ld %ld\n255\n" , dimension, dimension)){
        perror("Erreur lors de l'ecriture des commentaires pgm ou des informations pgm");
        return 0;
    }

    if (est_verbeux()) fprintf(stdout, "Ecriture de l'entête pgm : fait\n");

    return 1 ;
}


extern int pixmap_2_pgm(FILE *out, const Pixmap* const pixmap){
    if (est_verbeux()) fprintf(stdout, "\n-------ECRITURE PGM-------\n");

    unsigned long dimension = pixmap->dimension;

    
    unsigned long taille = dimension * dimension;
    unsigned long write = fwrite(pixmap->tab, sizeof(unsigned char), taille, out);

    if (est_verbeux()) fprintf(stdout, "Ecriture des pixels pgm : fait\n\tAttendus : %-15ld | Ecrits : %-15ld\n", taille, write);

    return write == taille * sizeof(char);
}
