#include <stdlib.h>
#include <stdint.h>

#include "segmentation.h"
#include "qtree.h"

/**
 * @brief 
 * 
 */
typedef void (*Fonction_lettre) (Qtree*, unsigned long);

/**
 * 
 * b = blanc
 * n = noir
 *************************************
 *   (0)          (1)          (2)
 *                          n n | n n 
 *               A | B      n b | b b      n n n n
 * | CARRÉE |-> ------- -> ----------- ->  n b b b 
 * |UNIFORME|    D | C      n b | b b      n b b b
 *                          n b | b b      n b b b
 *
 * L'objectif est d'obtenir un carré avec une ligne noir de pixel à gauche et une colonne de pixel noir en haut.
 * Pour cela, on divise en 4 le carré uniforme, et on colorie récursivement les carrés afin de ne colorier en noir qu'une ligne et une colonne en fonction de l'uniformité.
 *
 *  A est de la forme carrée uniforme, il aura une ligne noir à gauche et une colonne noir en haut
 *  B à une ligne noir en haut, le reste est blanc
 *  C est uniformément blanc
 *  D à une colonne noir à gauche
 *
 *
 */


static void segmente_A(Qtree* qtree, unsigned long i_noeud);
static void segmente_B(Qtree* qtree, unsigned long i_noeud);
static void segmente_C(Qtree* qtree, unsigned long i_noeud);
static void segmente_D(Qtree* qtree, unsigned long i_noeud);


/**
 * @brief 
 * 
 * @param qtree 
 * @param i_noeud 
 * @param array_f_segmente 
 * @param moyennes_feuilles tableau composé des couleurs à écrire dans les feuilles
 */
static void segmente_lettre(Qtree* qtree
                            , unsigned long i_noeud
                            , Fonction_lettre array_f_segmente[4]
                            , uint8_t moyennes_feuilles[4])
{
    unsigned long i_enfants = i_noeud * 4 + 1;
    if (is_noeud_interne(qtree, qtree->noeuds+i_enfants)){
        /* principe habituel d'appliquer l'algorithme sur chaque enfant */
        for (int j_enfant = 0; j_enfant < 4; j_enfant ++ ){
            array_f_segmente[j_enfant](qtree, i_enfants + j_enfant);
        }
    }

    else {
        for (int j_enfant = 0; j_enfant < 4; j_enfant ++ ){
            set_cell(&qtree->noeuds[i_enfants + j_enfant], moyennes_feuilles[j_enfant], 0, 0, 1);
        }
    }
    /* actualisiation du noeud interne en fonction de ses enfants */
    /* petite note : ici la moyenne peut-ếtre connue d'avance en fonction de la lettre : exemple C est toujours de moyenne 255, les autres dépendentt aussi du niveau*/
    set_noeud_interne(qtree, i_noeud);
}


static void segmente_A(Qtree* qtree, unsigned long i_noeud){

    Fonction_lettre array_f_segmente[4] = {segmente_A, segmente_B, segmente_C, segmente_D};
    uint8_t moyennes_feuilles[4] = {0, 0, 255, 0};
    segmente_lettre(qtree, i_noeud, array_f_segmente, moyennes_feuilles);
}

static void segmente_B(Qtree* qtree, unsigned long i_noeud){

    Fonction_lettre array_f_segmente[4] = {segmente_B, segmente_B, segmente_C, segmente_C};
    uint8_t moyennes_feuilles[4] = {0, 0, 255, 255};
    segmente_lettre(qtree, i_noeud, array_f_segmente, moyennes_feuilles);
}
static void segmente_C(Qtree* qtree, unsigned long i_noeud){

    Fonction_lettre array_f_segmente[4] = {segmente_C, segmente_C, segmente_C, segmente_C};
    uint8_t moyennes_feuilles[4] = {255, 255, 255, 255};
    segmente_lettre(qtree, i_noeud, array_f_segmente, moyennes_feuilles);
}
static void segmente_D(Qtree* qtree, unsigned long i_noeud){

    Fonction_lettre array_f_segmente[4] = {segmente_D, segmente_C, segmente_C, segmente_D};
    uint8_t moyennes_feuilles[4] = {0, 255, 255, 0};
    segmente_lettre(qtree, i_noeud, array_f_segmente, moyennes_feuilles);
}


/**
 * @brief Edite la grille en commencant par la racine 
 * 
 * @param qtree Adresse du qtree dont on édite la grille 
 * @param i Indice de la racine d'un sous arbre
 */
static void edit_qtree_segmentation_aux(Qtree* qtree, unsigned long i){
    
    /* Condition d'arrêt : on ne segmente que des noeuds internes */
    if ( i * 4 + 1 >= qtree->taille)
        return;
    
    /* édite les enfants */
    for (int j = 1; j <= 4 ; j++)
        edit_qtree_segmentation_aux(qtree, i * 4 + j); 

    /* si un noeud N'EST PAS uniforme */
    /* il ne doit pas être uniforme car on veut segmenter les noeuds non uniforme afin de voir l'uniformité de ceux qui le sont */
    if (!qtree->noeuds[i].marqueur){
        for (int enfant = 1; enfant <= 4; enfant++){
            unsigned long i_enfant = i * 4 + enfant;
            /* si enfant est un noeud interne */
            if (is_noeud_interne(qtree, qtree->noeuds+i_enfant)){
                /* s'il est uniforme on le segmente (sinon il sera de moyenne 0 - en vérité il n'y a même pas besoin de le recalculer mais l'algorithme le fait par "faciliter"-) */
                if (qtree->noeuds[i_enfant].marqueur)
                    segmente_A(qtree, i_enfant);
            }
            /* enfant est une feuille.. il est mis à 0 (noir)*/
            else 
                set_cell(&qtree->noeuds[i_enfant], 0, 0, 0, 1); 
        }
        /* on calcule la moyenne de noeud */
        set_noeud_interne(qtree, i);
    }

}


extern void edit_qtree_segmentation(Qtree* const qtree){
    edit_qtree_segmentation_aux(qtree, 0); 
}




