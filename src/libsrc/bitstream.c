#include <limits.h>
#include <assert.h>

#include "bitstream.h"
#include "qtree.h"
    
/**
 * @brief Incrémente le curseur de du bitstream si ca capacité est nulle
 * 
 * @param curr Adresse d'un BitStream dont on réinitialise la capacité, et incrémente le pointeur.
 */
static void inc_curr(BitStream* curr){
    assert(curr);

    if (curr->capa == 0){
        curr->ptr ++;
        curr->capa = 8;
    }
}

/**
 * @brief Pushbits sans débordement.
 * 
 * @param curr 
 * @param src 
 * @param nbit 
 */
static void pushbits_wo_debordement(BitStream* curr, uchar src, unsigned long nbit){
    assert (curr);
    assert (curr->capa && curr->capa <= CHAR_BIT);
    assert (nbit <= CHAR_BIT);
    assert (nbit <= curr->capa);

    /* on diminue puis on écrit */
    curr->capa -= nbit;
    /* on décale la source du nombre de place restante, afin décrire à partir de la première place vide  */
    *(curr->ptr) |= src << curr->capa ; 
}


/**
 * @brief Pushbits avec débodement
 * 
 * @param curr 
 * @param src 
 * @param nbit 
 */
static void pushbits_w_debordement(BitStream* curr, uchar src, unsigned long nbit){
    assert (curr);
    assert (curr->capa && curr->capa <= CHAR_BIT);
    assert (nbit <= CHAR_BIT);
    assert (nbit > curr->capa);

    int first_part = curr->capa;
    int scd_part = nbit - first_part;
    /* Étant donné qu'on écrit que des char : une écriture avec débordement 2équivaut à 2 écritures avec débordement  */
    /* on écrit la première partie */
    pushbits_wo_debordement(curr, src >> scd_part, first_part);
    /* il n'y a plus de place dans le cur->capa */
    inc_curr(curr);
    /* on écrit la seconde partie */
    pushbits_wo_debordement(curr, src, scd_part);
}



static void pushbits(BitStream* curr, uchar src, unsigned long nbit){
    assert (curr);

    inc_curr(curr);
    /* capacité insuffisante */
    if (nbit > curr->capa){
        pushbits_w_debordement(curr, src, nbit);
    }
    /* capacité suffisante*/
    else {
        pushbits_wo_debordement(curr, src, nbit);
    }
}


extern unsigned long push_pixel(BitStream* curr, Cellule* noeud){
    pushbits(curr, noeud->moyenne, 8);
    return 8;
}

extern unsigned long push_flags(BitStream* curr, Cellule* noeud){

    pushbits(curr, noeud->erreur, 2); 
    unsigned long written = 2;
    /* l'erreur est succédée par l'uniformité uniquement si elle est nulle*/
    if (!noeud->erreur){
        pushbits(curr, noeud->marqueur, 1);
        written++;
    }
    return written;
}

extern unsigned long push_noeud(BitStream* curr, Cellule* noeud){
    
    return push_pixel(curr, noeud) + push_flags(curr, noeud);
}



static void pullbits_wo_debordement(BitStream* curr, uchar* dest, unsigned long nbit){
    assert (curr);
    assert (curr->capa && curr->capa <= CHAR_BIT);
    assert (nbit <= CHAR_BIT);
    assert (nbit <= curr->capa);
    
    curr->capa -= nbit;
    /* même principe que pushbit, la partie droite sert à vider les 8 - nbit bits de poid fort (jusqte au cas où)*/
    (*dest) |= ((*(curr->ptr)) >> curr->capa) & ((uchar)255  >> (CHAR_BIT - nbit));
}

static void pullbits_w_debordement(BitStream* curr, uchar* dest, unsigned long nbit){
    assert (curr);
    assert (curr->capa && curr->capa <= CHAR_BIT);
    assert (nbit <= CHAR_BIT);
    assert (nbit > curr->capa);

    int first_part = curr->capa;
    int scd_part = nbit - first_part;

    /* encore une fois : pullbits est le symétrique de pushbits*/
    pullbits_wo_debordement(curr, dest, first_part);

    inc_curr(curr);
    (*dest) <<= scd_part;

    pullbits_wo_debordement(curr, dest, scd_part);
}


static void pullbits(BitStream* curr, uchar* dest, unsigned long nbit){
    assert (curr);

    inc_curr(curr);

    if (nbit > curr->capa){
        pullbits_w_debordement(curr, dest, nbit);
    }
    else {
        pullbits_wo_debordement(curr, dest, nbit);
    }
}


extern unsigned long pull_moyenne(Cellule* noeud, BitStream* curr){
    pullbits(curr, &noeud->moyenne, 8); 
    return 8;
}

extern unsigned long pull_flag(Cellule* noeud, BitStream* curr){
    
    unsigned long long read = 2;
    unsigned char bits = 0;
    pullbits(curr, &bits, 2); 
    noeud->erreur = bits;
    /* On écrit les l'uniformité, conformément à l'algo, uniquement si erreur est nulle  */
    if (!noeud->erreur){
        bits = 0;
        pullbits(curr, &bits, 1);
        noeud->marqueur = bits;
        read++;
    }

    return read;
}


extern unsigned long pull_noeud(BitStream* curr, Cellule* noeud){
    return pull_moyenne(noeud, curr) + pull_flag(noeud, curr); 
}
