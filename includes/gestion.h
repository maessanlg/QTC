#ifndef GESTION_H
#define GESTION_H

/**
 * @brief active la verbose
 * 
 */
void active_verbose();
/**
 * @brief Vérifie si la verbosité est activée 
 * 
 * @return int activée : 1 | inactivée : 0 
 */
int est_verbeux();

/**
 * @brief Active le flag qui permet l'édition de la grille de segmentation
 * 
 */
void active_segmentation();

/**
 * @brief Vérifie si la segmentation est activée 
 * 
 * @return int activée : 1 | inactivée : 0 
 */
int is_segmentation();

/**
 * @brief Modifie la variable alpha du filtrage
 * 
 * @param alpha Nouvel alpha 
 */
void set_alpha_filtrage(double alpha);

/**
 * @brief Get the alpha object
 * 
 * @return double Variable alpha qui est un coef multiplicateur du seuil
 */
double get_alpha();

/**
 * @brief 
 * 
 * @param new 
 * @param old 
 * @param prefix 
 * @param suffix 
 */
void change_suffix_prefix(char* new, char* old, char* prefix, char* suffix);

/**
 * @brief Vérifie la cohérence des appels de fonction et des fichiers d'entrée et de sortie
 * 
 * @param fun 
 * @param in 
 * @param out 
 * @return int 
 */
int is_bon_format(int (*fun)(char*, char*), char* in, char* out);

#endif