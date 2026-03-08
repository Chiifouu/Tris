/************************************************************
*
*   Ce fichier contient les declarations necessaires pour
*    utiliser la librairie list
*
*   F. Balmas 2023
*
*************************************************************/
#ifndef LISTE_H
#define LISTE_H

#define MAX_NAME_LENGTH 10 

struct linked {
    int nb; // champ compteur dans struct linked
    char a[MAX_NAME_LENGTH];
    char b[MAX_NAME_LENGTH];
    char c[MAX_NAME_LENGTH];
    // le nom, max 20 char
    struct linked *cell; // pointeur sur le chainon suivant
};

// creation du type LINKED pour simplifier les declarations
typedef struct linked *LINKED;


// alloue un chainon
LINKED alloc_list(void);
// initialise un chainon
void init_list(LINKED p);
// ajoute un chainon au debut de la liste
void add_begin (LINKED t, LINKED l);
// ajoute a la fin
void add_end (LINKED t, LINKED l);
// enleve au debut
LINKED remove_begin (LINKED t);
// enleve a la fin
LINKED remove_end (LINKED t);
// affiche le contenu d'une liste
void print_list (LINKED l);
// affiche un chainon
void print_nom(LINKED p);
// teste si un elt appartient a une liste
LINKED member (char *x, LINKED l);
// cazcule la longueur de la liste
int length(LINKED l);

#endif