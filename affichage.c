#include <stdio.h>
#include "affichage.h"

static void afficher_etat(t_etat etat){
    switch(etat){
        case OUVERTE: printf("OUVERTE"); break;
        case FERMEE: printf("FERMEE"); break;
        case TERMINEE: printf("TERMINEE"); break;
    }
}

void afficher_competition(a_competition ceci){
    printf("Etat de la competition : ");
    afficher_etat(ceci->l_etat);
    printf("\n");
    printf("Inscrits : %d / %d\n", ceci->le_nb_inscrits, ceci->le_nb_max_participants);
    printf("Matchs en attente de resultat :\n");
    for(int i = 0; i < ceci->le_nb_matchs; i++){
        a_match m = ceci->les_matchs[i];
        if(m->le_competiteur_1 != NULL && m->le_competiteur_2 != NULL && m->le_vainqueur == NULL){
            printf("  - %s vs %s\n", m->le_competiteur_1->le_pseudo, m->le_competiteur_2->le_pseudo);
        }
    }
    if(ceci->l_etat == TERMINEE){
        printf("Vainqueur du tournoi : %s\n", ceci->la_racine->le_vainqueur->le_pseudo);
    }
}

/* retrouve l'indice d'un match dans ceci->les_matchs, -1 si NULL ou introuvable */
static int trouver_indice_match(a_competition ceci, a_match m){
    if(m == NULL){
        return -1;
    }
    for(int i = 0; i < ceci->le_nb_matchs; i++){
        if(ceci->les_matchs[i] == m){
            return i;
        }
    }
    return -1;
}

void afficher_debug(a_competition ceci){
    printf("=== DEBUG COMPETITION ===\n");
    printf("Etat : ");
    afficher_etat(ceci->l_etat);
    printf("\n");
    printf("Inscrits : %d / %d\n", ceci->le_nb_inscrits, ceci->le_nb_max_participants);
    printf("Matchs (%d) :\n", ceci->le_nb_matchs);
    for(int i = 0; i < ceci->le_nb_matchs; i++){
        a_match m = ceci->les_matchs[i];
        int id_parent = trouver_indice_match(ceci, m->le_match_parent);

        printf("  [%d] %s vs %s",
            i,
            m->le_competiteur_1 != NULL ? m->le_competiteur_1->le_pseudo : "?",
            m->le_competiteur_2 != NULL ? m->le_competiteur_2->le_pseudo : "?");

        if(m->le_vainqueur != NULL){
            printf(" -> vainqueur : %s", m->le_vainqueur->le_pseudo);
        }

        if(id_parent != -1){
            printf(" (parent : [%d])", id_parent);
        }else{
            printf(" (finale)");
        }

        printf("\n");
    }
}
