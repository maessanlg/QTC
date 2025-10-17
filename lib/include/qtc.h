#ifndef QTC_H
#define QTC_H

/**
 * @brief Encode le contenu de file_in dans celui de file_out
 * Elle ne vérifie pas les extensions de fichiers. Si le fichier d'entrée est mal formaté ou s'il n'existe pas : la fonction plante.
 * Les autres erreurs sont liées à la mémoire.
 * @param file_in Un fichier pgm
 * @param file_out Un fichier qtc
 * @return int 1 en cas de succes 0 en cas d'echec
 */
int encode(char* file_in, char* file_out);
/**
 * @brief Décode le contenu de file_in dans celui de file_out
 * Elle ne vérifie pas les extensions de fichiers. Si le fichier d'entrée est mal formaté ou s'il n'existe pas : la fonction plante.
 * Les autres erreurs sont liées à la mémoire.
 * @param file_in Un fichier qtc
 * @param file_out Un fichier pgm
 * @return int 1 en cas de succes 0 en cas d'echec
 */
int decode(char* file_in, char* file_out);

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
 * @brief Modifie la variable alpha du filtrage
 * 
 * @param alpha Nouvel alpha 
 */
void set_alpha_filtrage(double alpha);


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