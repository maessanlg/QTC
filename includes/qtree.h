

#ifndef QTREE_H
    #define QTREE_H
 
    #include "pixmap.h"
    


/** Cellule (aussi identifié comme noeud dans les commentaires et les identificateurs de fonctions ou variables) contenue dans un arbre */
typedef struct {
    /* La variance du noeud */
    double var;
    /* La moyenne calculée ou bien si le noeud est une feuille : la valeur d'un pixel */
    unsigned char moyenne;
    /* L'erreur de la moyenne : entre 0 et 4 donc ne nécéssite que 2bits */
    unsigned char erreur:2;
    /* Marqueur d'uniformité du noeud : un flag */
    unsigned char marqueur:1;
    /**
     * @brief Un deuxième flag. Ce champ est juste une aide pour le codec. Il n'est ecrit/lu nul part. 
     * Il est lié à l'uniformité : 
     * - Lors de la compression si un noeud est uniforme : on l'écrit mais ses enfants ne doivent plus être écrit : désactive ce flag. 
     * - Lors de la decompression si un noeud lu est uniforme : ses enfants ont pris la valeur de ses champs : il ne doivent plus être lu : on active ce flag. 
     * 
     */
    unsigned char est_init:1;
} Cellule;

/** Stoque l'arbre qui est un tas quaternaire */
typedef struct {
    /** Tableau de noeuds (ou de cellule) de l'arbre */
    Cellule* noeuds;
    /** Taille du tas */
    unsigned long long taille;
    /** Nombre ne niveau de l'arbre */
    unsigned long hauteur;
} Qtree;


/** Stoque les variables nécéssaire au filtrage qui sont réactualisées au fil de la construction de l'arbre  */
typedef struct {
    /** La somme des variances */
    double sumvar;
    /** La variance maximale contenue dans l'arbre */
    double maxvar;
} Variances;

/**
 * @brief Calcule a taille d'un qtree en fonction d'une auteur. 
 * 
 * @param hauteur Hauteur de l'arbre (nombre de niveau).
 * @return unsigned long Somme du nombre de noeud à chaque niveau
 */
unsigned long qtaille(int hauteur);

/**
 * @brief Alloue (calloc) un tableau de taille @link qtaille @endlink de hauteur dans la structure *qtree
 * 
 * @param qtree Adresse du qtree dans lequel on alloue le tableau
 * @param hauteur Hauteur de l'arbre (nombre de niveau).
 * @return int 1 en cas de succes | 0 en cas d'erreur
 */
extern int alloue_qtree(Qtree* const qtree, unsigned long hauteur);

/**
 * @brief Libère le tableau dans *qtree. Mets à 0 tous les champs du qtree
 * 
 * @param qtree Adresse du qtree dont on libère le tableau
 */
extern void libere_qtree(Qtree* const qtree);

/**
 * @brief Vérifie qu'un noeud est un noeud interne.
 * 
 * @param qtree Adresse du qtree. Le test est effectué avec la taille contenue dans qtree.
 * @param noeud L'addresse du noeud dont on veut vérifier la position.
 * @return int 1 : *noeud est un noeud interne | 0 : *noeud n'est pas un noeud interne. 
 */
int is_noeud_interne(const Qtree* const qtree, const Cellule* const noeud);

/**
 * @brief Renvoie l'adresse de la dernière cellule noeud interne du tableau de noeud contenu dans le qtree.
 * 
 * @param qtree Adresse du qtree. On utilise son tableau et sa taille.
 * @return Cellule* Adresse de la dernière cellule interne.
 */
Cellule* last_noeud_interne(const Qtree* const qtree);

/**
 * @brief Remplit un noeud interne en fonction de ses 4 enfants. 
 * 
 * @param qtree Adresse du qtree. On utilise son tableau.
 * @param i Indice du noeud à remplir.
 * @return unsigned int Somme des 4 enfants de noeud[i]
 */
unsigned int set_noeud_interne(const Qtree* const qtree, unsigned long i);

/**
 * @brief Set the cell object
 * 
 * @param cell Adresse de la cellule à modifier.
 * @param moyenne 
 * @param erreur 
 * @param uniformite 
 * @param est_init 
 */
void set_cell(Cellule* const cell, unsigned char moyenne, unsigned char erreur, unsigned char uniformite, int est_init);


/**
 * @brief Convertit un pixmap en qtree.
 * 
 * @param qtree Adresse du qtree. Destination.
 * @param pixmap Adresse du pixmap. Source
 * @param variances Addresse de la Variance à initialiser pendant la construction de l'arbre.
 * @return int 1 en cas de succes | 0 en cas d'erreur
 */
int pixmap_2_qtree(Qtree* const qtree, const Pixmap* const pixmap, Variances* const variances);


/**
 * @brief Convertit un pixmap en qtree.
 * 
 * @param qtree Adresse du qtree. Destination.
 * @param pixmap Adresse du pixmap. Source
 * @param variances Addresse de la Variance à initialiser pendant la construction de l'arbre.
 * @return int 1 en cas de succes | 0 en cas d'erreur
 */
int qtree_2_pixmap(Pixmap* const pixmap, const Qtree* const qtree);


#endif




/**
 * [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17]
 * 
 * 0
 * |_1                                                        2                 3             4
 *   |_5             6             7             8            |_9 10 11 12      |_13 14 15 16 |_17 18 19 20
 *     |_21 22 23 24 |_25 26 27 28 |_29 30 31 32 |_33 34 35 36  |_37 38 39 40 
 * 
 * 
 * parent[i] = 
 * 
 * 
 * 
 * 
 */