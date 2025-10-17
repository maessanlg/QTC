#ifndef SEGMENTATION_H
#define SEGMENTATION_H

#include "qtree.h"

/**
 * @brief Edite le qtree afin de faire apparaitre une grille de segmentation : cette fonction écrase les valeurs contenu dans le tableau de noeud initial : le quadtree initial ne pourra plus être reconstitué.
 * 
 * @param qtree Adresse du qtree dont on veut éditer la grille de segmentation
 */
void edit_qtree_segmentation(Qtree* const qtree);

#endif