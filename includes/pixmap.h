#include <stdio.h>

#ifndef PIXMAP_H
    #define PIXMAP_H

    /** Stoque les données pgm */
    typedef struct {
        /** Tableau de de pixels contenu dans le pgm */
        unsigned char* tab;
        /** Taille du tableau */
        unsigned long dimension;
    } Pixmap;

    /**
    * @brief Alloue (calloc) un tableau de taille (dimmention² + 1) dans la structure *pixmap
    * 
    * @param pixmap adresse d'un pixmap
    * @return int 1 en cas de succes | 0 en cas d'erreur
    */
    int alloue_pixmap(Pixmap* const pixmap);

    /**
     * @brief Libère le tableau dans *pixmap. Mets à 0 tous les champs du pixmap
     * 
     * @param pixmap  adresse du pixmap
     */
    void libere_pixmap(Pixmap* const pixmap);

    

    /**
     * @brief Lit les pixels contenus dans le fichier in, et les stoque dans le tableau contenu dans *pixmap. 
     *
     * Cette fonction appel @link alloue_pixmap @endlink. Elle alloue mais ne libère pas. 
     * 
     * @param in Un pointeur vers le fichier pgm 
     * @param pixmap L'adresse du pixmap qui va contenir la dimension lue
     * @return int 1 en cas de succes | 0 en cas d'erreur
     */
    int pgm_2_pixmap(FILE* in, Pixmap* pixmap);
    
    /**
     * @brief Ecrit le tableau contenu dans *pixmap dans le fichier out
     * 
     * @param out Un pointeur vers le fichier dans lequel on écrit
     * @param pixmap L'adresse du pixmap qui contient le tableau à ecrire
     * @return int 1 en cas de succes | 0 en cas d'erreur 
     */
    int pixmap_2_pgm(FILE *out, const Pixmap* const pixmap);

    /**
     * @brief Ecrit un en-tête dans un fichier pgm. Cet en-tête contient le format, la date de compression et de decompression en commentaires et les dimension et la profondeur. 
     * 
     * @param out Un pointeur vers le fichier dans lequel on écrit
     * @param dimension Dimension à ecrire dans le fichier pgm
     * @param in_4_comment Pointeur vers le fichier qtc qui contient la date de compression 
     * @return int 1 en cas de succes | 0 en cas d'erreur
     */
    int ecrit_entete(FILE *out, unsigned long dimension, FILE* in_4_comment);


#endif