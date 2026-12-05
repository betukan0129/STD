#ifndef MENU_H
#define MENU_H
#include "competition.h"

int lire_entier_securise(char* message, int min, int max);


void lire_chaine_securisee(char* message, char* dans, int taille_max);


void menu_principal(void);

#endif // MENU_H
