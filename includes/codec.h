#ifndef CODEC_H
#define CODEC_H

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


#endif