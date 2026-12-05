#ifndef MATCH_H
#define MATCH_H
#include "arbre.h"


a_competiteur nouveau_competiteur(char* pseudo);

void detruire_competiteur(a_competiteur* ceci);


void propager_vainqueur(a_match ceci);


int enregistrer_resultat(a_match match, a_competiteur vainqueur);

#endif // MATCH_H
