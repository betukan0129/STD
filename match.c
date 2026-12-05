#include <stdlib.h>
#include <string.h>
#include "match.h"

a_competiteur nouveau_competiteur(char* pseudo){
    a_competiteur res = malloc(sizeof(t_competiteur));
    res->le_pseudo = malloc(strlen(pseudo) + 1);
    strcpy(res->le_pseudo, pseudo);
    return res;
}

void detruire_competiteur(a_competiteur* ceci){
    free((*ceci)->le_pseudo);
    free(*ceci);
    *ceci = NULL;
}

void propager_vainqueur(a_match ceci){
    a_match parent = ceci->le_match_parent;
    if(parent == NULL){
        return;
    }
    if(parent->le_match_gauche == ceci){
        parent->le_competiteur_1 = ceci->le_vainqueur;
    }else{
        parent->le_competiteur_2 = ceci->le_vainqueur;
    }
}

int enregistrer_resultat(a_match match, a_competiteur vainqueur){
    if(match->le_vainqueur != NULL){
        return 0; /* déjà joué */
    }
    if(match->le_competiteur_1 == NULL || match->le_competiteur_2 == NULL){
        return 0; /* les deux compétiteurs ne sont pas encore connus */
    }
    if(vainqueur != match->le_competiteur_1 && vainqueur != match->le_competiteur_2){
        return 0; /* le vainqueur donné n'est pas un des deux joueurs du match */
    }
    match->le_vainqueur = vainqueur;
    propager_vainqueur(match);
    return 1;
}
