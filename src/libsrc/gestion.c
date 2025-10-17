#include <string.h>
#include <assert.h>

#include "gestion.h"
#include "codec.h"

static int segmentation = 0;
static double alpha_filtrage = 0;
static int verbose = 0;


extern void active_verbose(){
    verbose = 1;
}

extern int est_verbeux(){
    return verbose;
}

extern void active_segmentation(){
    segmentation = 1;
}

extern int is_segmentation(){
    return segmentation;
}

extern void set_alpha_filtrage(double alpha){
    alpha_filtrage = alpha;
}

extern double get_alpha(){
    return alpha_filtrage;
}


extern int is_bon_format(int (*fun)(char*, char*), char* in, char* out){
    if (!in) return 0;
    int debut_extention_in = (int) strlen(in) - 4;
    int debut_extention_out = (out) ? (int) strlen(out) - 4 : 0;
    int in_codec = 1;
    int out_codec = 1;
    // set in_codec
    if (debut_extention_in > 0){
        if (!strcmp(in + debut_extention_in, ".pgm"))
            in_codec = 'c';
        else if (!strcmp(in + debut_extention_in, ".qtc"))
            in_codec = 'u';
    }
    // set out_codec
    if (!out)
        out_codec = 0;
    else if (debut_extention_out > 0){
        if (!strcmp(out + debut_extention_out, ".pgm"))
            out_codec = 'u';
        else if (!strcmp(out + debut_extention_out, ".qtc"))
            out_codec = 'c';
    }
    // verif cohérence
    if (fun == encode && in_codec == 'c' && (!out_codec || out_codec == 'c'))
        return 1;
    if (fun == decode && in_codec == 'u' && (!out_codec || out_codec == 'u'))
        return 1;

    return 0;
}



static int extract_name(char* new_name, char *file){
    char* start_name = strrchr(file, '/');
    if (!start_name){
        start_name = file;
    }
    else 
        start_name++; 
    strcpy(new_name, start_name);

    char* last_dot = strrchr(new_name, '.');
    if (!last_dot){
        return 0;
    }
    *last_dot = 0;
    return 1;
}

static void add_prefix(char* name, char* prefix){
    assert (prefix);
    size_t suff_t = strlen(prefix);
    size_t name_t = strlen(name);
    memcpy(name + suff_t, name, name_t);
    memcpy(name , prefix, suff_t);
}

static void add_suffix(char* name, char* suffix){
    /*s'assurer que c'est pas n'importequoi*/
    strcpy(name + strlen(name), suffix);
}

extern void change_suffix_prefix(char* new, char* old, char* prefix, char* suffix){
    extract_name(new, old);
    add_prefix(new, prefix);
    add_suffix(new, suffix);
}

