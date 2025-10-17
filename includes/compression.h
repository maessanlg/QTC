
#ifndef COMPRESSION_H
    #define COMPRESSION_H

    #include <stdio.h>
    #include "qtree.h"  

/**
 * @brief Lit le contenu du qtree et l'interprète afin de n'écrire que les informations necessaires
 * Cette fonction fait appel à alloue_qtree. Elle ne libère pas la mémoire, if faudra donc la faire suivre d'un libere_qtree. 
 *
 * @param out Adresse du fichier qtc dans lequel on écrit l'arbre
 * @param qtree Adresse du qtree à écrire
 * @return int 1 en cas de succes | 0 en cas d'erreur 
 */
extern int qtree_2_qtc(FILE *out, Qtree* qtree);

/**
 * @brief Lit le contenu du qtc et les interprète afin de reconstituer le qtree. 
 * 
 * @param qtree Adresse du qtree destionation qui contiendra un nouvel arbre déduit du qrc
 * @param in Adresse du fichier qtc duquel on lit les données à interpréter  du qtree 
 * @return int 1 en cas de succes | 0 en cas d'erreur
 */
extern int qtc_2_qtree(Qtree* qtree, FILE *in);


#endif