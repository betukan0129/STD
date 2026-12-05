#include <stdio.h>
#include "sauvegarde.h"

static void ecrire_match_fichier(FILE* f, a_match m){
    fprintf(f, "%s vs %s",
        m->le_competiteur_1 != NULL ? m->le_competiteur_1->le_pseudo : "?",
        m->le_competiteur_2 != NULL ? m->le_competiteur_2->le_pseudo : "?");
    if(m->le_vainqueur != NULL){
        fprintf(f, " -> %s", m->le_vainqueur->le_pseudo);
    }
    fprintf(f, "\n");
}

void sauvegarder_competition(a_competition ceci, char* chemin){
    FILE* f = fopen(chemin, "w");
    if(f == NULL){
        perror("impossible d'ouvrir le fichier de sauvegarde");
        return;
    }
    for(int i = 0; i < ceci->le_nb_matchs; i++){
        ecrire_match_fichier(f, ceci->les_matchs[i]);
    }
    fclose(f);
}
