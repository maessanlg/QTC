#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include <math.h>
#include <getopt.h>


#include <qtc.h>


void help(char* exec){
    printf("Ceci est une aide pour executer %s\n", exec);
    printf("\nSynopsisis\n\t%s -c -i FILE [OPTION] ...\n ", exec);
    printf("\t%s -u -i FILE [OPTION] ...\n ", exec);
    printf("\nDescrption : \n  Encode un fichier pgm ou bien decode un fichier qtc\n");
    printf("\t-c\n\t\tactive l'encodeur\n");
    printf("\t-u\n\t\tactive le décodeur\n");
    printf("\t-i FILE \n\t\tPrend FILE en fichier de lecture\n");
    printf("\t-o FILE_out \n\t\tPrend FILE_out en fichier d'ecrture. FILE_out = {QTC|PGM}/out.{pgm|qtc} par défaut\n");
    printf("\t-g \n\t\tEdite une grille de segmentation dans 'FILE_out'_g.pgm\n");
    printf("\t-a REEL\n\t\t Le coefficient multiplicateur du filtrage est REEL. Par défaut il n'y a pas de filtrage, donc REEL <= 1\n");
    printf("\t-v\n\t\tActive le mode verbeux\n");
    printf("\t-h\n\t\tAffiche cette aide\n");
    printf("\n  exit status : \n\t0 : OK,\n\t1 : erreur dans l'execution de codec\n\t2 : erreur en ligne de commande\n\n");
    
}


int main(int argc, char** argv){

    int opt;
    int (*fun)(char*, char*) = NULL;
    char *in_name = NULL, *out_name = NULL;
    /* gestion des arguments */
    while ((opt = getopt(argc, argv, "cui:o:a:gvh")) != -1) { 
        switch (opt) {
        
        /* encode */
        case 'c' :
            fun = encode; break;
        /* decode */
        case 'u' :
            fun = decode; break;
        /* -in */
        case 'i':
            in_name = optarg; break;
        /* out */
        case 'o' :
            out_name = optarg; break;
        /* edite la grille */
        case 'g' :
            active_segmentation(); break;
        /* met in alpha particulier */
        case 'a' :
            set_alpha_filtrage(atof(optarg));break;
        /* verbose */
        case 'v' :
            active_verbose(); break;
        /* help */
        case 'h' :
            help(argv[0]);
            return 0;    
        /* pb */
        case '?':
            fprintf(stdout, "warning : unknown option -%c\n", optopt);
            break;
        default :
            fprintf(stdout, "on est rentré dans le default warning : extra argument %s\n", optarg); 
    }
}
    /* vérifie qu'il ya bien eu -i et -(c|u) et */
    if (!fun || !in_name){
        help(argv[0]);
        return 2;
    }
    /* vérifie que les formats des fichiers entrée/sortie sont cohérents avec la fonction à appeler  */
    if (!is_bon_format(fun, in_name, out_name)){
        perror("les fichiers d'entrée et/ou de sortie ne sont pas cohérents avec l'option de codage et ou de décodage");
        help(argv[0]);
        return 2;
    }
    /* vérifie qu'il y apas des arg en trop */
    for (; optind < argc ; optind++){
        fprintf(stdout, "warning : extra argument %s\n", argv[optind]); 
        help(argv[0]);
        return 2;
    } 

    /* enfin : appel de la functione encode/decode */
    if (!fun(in_name, out_name)){
        perror("erreur durant l'execution");
        return 1;
    }
    if (est_verbeux())fprintf(stdout, "\nfin\n\n");
    return 0;
}
