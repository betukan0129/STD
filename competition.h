#ifndef COMPETITION_H
#define COMPETITION_H
#include "arbre.h"
#include "match.h"


typedef enum {
    OUVERTE,
    FERMEE,
    TERMINEE
} t_etat;


typedef struct s_competition {
    a_match la_racine;
    a_match* les_matchs;
    int le_nb_matchs;
    int le_nb_tours;
    int le_nb_max_participants;
    a_competiteur* les_competiteurs;
    int le_nb_inscrits;
    t_etat l_etat;
} t_competition;

typedef t_competition* a_competition;

a_competition nouvelle_competition(int nb_tours);
void finaliser_competition(a_competition* ceci);

int pseudo_deja_utilise(a_competition ceci, char* pseudo);
int ajouter_competiteur(a_competition ceci, char* pseudo);


void repartir_inscrits(a_competition ceci);


void resoudre_byes(a_competition ceci);


void fermer_competition(a_competition ceci);


int enregistrer_resultat_competition(a_competition ceci, a_match match, a_competiteur vainqueur);

#endif // COMPETITION_H
