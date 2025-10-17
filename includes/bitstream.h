
#ifndef BITSTREAM_H
#define BITSTREAM_H

#include "qtree.h"


/** uniquement utilisé dans le bitstream */
typedef unsigned char uchar;

/** Permet la lecture et l'ecriture de bits et plus d'octets */
typedef struct { 
    /** L'adresse courante de stream */
    uchar* ptr; 
    /** La capacité courante du stream */
    unsigned long capa; 
} BitStream;


/**
 * @brief Ecrit un pixel dans un bitstream.
 * 
 * @param curr L'adresse vers un BitStream
 * @param noeud L'adresse d'une cellule dont on doit ecrire la moyenne
 * @return unsigned long 8 : sizeof(unisigne char)
 */
extern unsigned long push_pixel(BitStream* curr, Cellule* noeud);

/**
 * @brief Ecrit le l'erreur et l'unifomormité si necessaire dans un bitstream
 * 
 * @param curr L'adresse vers un BitStream
 * @param noeud L'adresse d'une cellule dont on doit ecrire l'erreur et l'uniformité
 * @return unsigned long 2 si erreur non nulle, 3 sinon
 */
extern unsigned long push_flags(BitStream* curr, Cellule* noeud);

/**
 * @brief Ecrit les information necessaire d'un noeud dans un bitstream
 * 
 * @param curr L'adresse vers un BitStream
 * @param noeud L'adresse d'une cellule dont on doit ecrire la moyenne, l'erreur et l'uniformité si nécessaire
 * @return unsigned long 10 ou 11 ( 8 + 2|3)
 */
extern unsigned long push_noeud(BitStream* curr, Cellule* noeud);

/**
 * @brief Li un pixel dans un bitstream et l'ecrit dans un noeud.
 * 
 * @param noeud L'adresse d'une cellule dont on doit lire la moyenne
 * @param curr L'adresse vers un BitStream dans lequel on ecrit
 * @return unsigned long 8 : sizeof(unisigne char)
 */
extern unsigned long pull_moyenne(Cellule* noeud, BitStream* curr);

/**
 * @brief Li l'erreur et l'uniformité si necessaire dans un bitstream et l'ecrit dans un noued.
 * 
 * @param noeud L'adresse d'une cellule dont on doit lire l'erreur et l'uniformité
 * @param curr L'adresse vers un BitStream dans lequel on ecrit
 * @return unsigned long 2 ou 3 : sizeof(unisigne char)
 */
extern unsigned long pull_flag(Cellule* noeud, BitStream* curr);


/**
 * @brief Li les informations necessaires dans un bitstream et l'ecrit dans un noeud
 * 
 * @param curr L'adresse vers un BitStream
 * @param noeud L'adresse d'une cellule dont on doit ecrire la moyenne, l'erreur et l'uniformité si nécessaire
 * @return unsigned long 10 ou 11 ( 8 + 2|3)
 */
extern unsigned long pull_noeud(BitStream* curr, Cellule* noeud);

#endif