#ifndef FILTRAGE_H
#define FILTRAGE_H

#include "qtree.h"


/**
 * @brief Actualise les champs medvar et maxvar de *variances en fonction d'un variance
 * 
 * @param variances Adresse du conteneur de medvar et maxvar
 * @param variance Variance qui permet l'actualisation
 */
void set_variances(Variances* const  variances, double variance);

/**
 * @brief Conformément à la formule de variance : calcule une variance en fonction d'une moyenne et des moyennes et variances d'une fraterie.
 * 
 * @param moyenne moyenne (d'un noeud)
 * @param enfants tableau de 4 frères grâce auxquels on calcule la variance 
 * @return double variance
 */
double calcule_var(double moyenne, const Cellule* const enfants);

/**
 * @brief Filtre un qtree en fonction d'un alpha et des variances calculée 
 * 
 * @param qtree 
 * @param variances conteneur mour medvar et maxvar
 * @param alpha coefficient par lequel on multiplie le seuil afin d'augmenter le filtrage progressivement : il doit être évolutive.
 * @return int 
 */
void filtrage(Qtree* const qtree, const Variances* const variances,  double alpha);
#endif