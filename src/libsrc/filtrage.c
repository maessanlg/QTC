#include <math.h>
#include <stdio.h>

#include "filtrage.h"
#include "qtree.h"
#include "gestion.h"



extern double calcule_var(double moyenne, const Cellule* enfants){
    double somme = 0;
    double diff_moy;
    double moyenne_enfant;

    for (int i = 0; i < 4; i++, enfants++){
        moyenne_enfant = enfants->moyenne + enfants->erreur / 4.0;
        diff_moy = moyenne - moyenne_enfant;
        somme += (enfants->var * enfants->var) + (diff_moy * diff_moy);
    }
    return sqrt(somme) / 4;
}

extern void set_variances(Variances* const variances, double variance){
    if (variance > variances->maxvar)
        variances->maxvar = variance;
    variances->sumvar += variance;
}


/**
 * pseudo-code de la consigne traduit en C 
 */
static int filtrage_aux(Qtree* const qtree, double seuil, double alpha, unsigned long i_noeud, unsigned long niveau){
    
    Cellule *node = qtree->noeuds + i_noeud;
    
    if (node->marqueur == 1) return 1;
    if (niveau == qtree->hauteur) return 1;

    int s = 0;
    
    for (int enfant = 1; enfant <= 4; enfant++)
        s += filtrage_aux(qtree, seuil * alpha, alpha, i_noeud * 4 + enfant, niveau+1);

    if ( s < 4 || node->var > seuil)
        return 0;
    
    node->erreur = 0;
    node->marqueur = 1;
    return 1;
}

extern void filtrage(Qtree* const qtree, const Variances* const variances,  double alpha){
    /* seuil initial */
    double seuil = variances->sumvar  / qtree->taille / variances->maxvar;
    if (est_verbeux()) fprintf(stdout, "FILTRAGE : seuil de départ = %4.3f\n", seuil);
    filtrage_aux(qtree, seuil, alpha, 0, 0);
}

