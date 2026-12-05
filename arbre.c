#include <stdlib.h>
#include <stdio.h>
#include "arbre.h"

a_match nouveau_match(a_match gauche, a_match droite, a_match parent){
    a_match res = malloc(sizeof(t_match));
    res->le_competiteur_1 = NULL;
    res->le_competiteur_2 = NULL;
    res->le_vainqueur = NULL;
    res->le_match_gauche = gauche;
    res->le_match_droit = droite;
    res->le_match_parent = parent;
    return res;
}

/* construit un sous-arbre de hauteur "profondeur" (0 = une feuille),
   remplit tableau au passage (ordre postfixe : les enfants avant le parent) */
static a_match construire_sous_arbre(int profondeur, a_match parent, a_match* tableau, int* indice){
    a_match ceci = nouveau_match(NULL, NULL, parent);
    if(profondeur > 0){
        ceci->le_match_gauche = construire_sous_arbre(profondeur - 1, ceci, tableau, indice);
        ceci->le_match_droit = construire_sous_arbre(profondeur - 1, ceci, tableau, indice);
    }
    tableau[*indice] = ceci;
    (*indice)++;
    return ceci;
}

a_match construire_arbre(int nb_tours, a_match** tableau_sortie, int* nb_matchs_sortie){
    int nb_matchs = (nb_tours*nb_tours) - 1; /* 2^nb_tours - 1 matchs au total */
    a_match* tableau = malloc(nb_matchs * sizeof(a_match));
    int indice = 0;
    a_match racine = construire_sous_arbre(nb_tours - 1, NULL, tableau, &indice);
    *tableau_sortie = tableau;
    *nb_matchs_sortie = nb_matchs;
    return racine;
}

void detruire_arbre(a_match racine){
    if(racine == NULL){
        return;
    }
    detruire_arbre(racine->le_match_gauche);
    detruire_arbre(racine->le_match_droit);
    free(racine);
}

void afficher_arbre_debug(a_match racine, int decalage){
    if(racine == NULL){
        return;
    }
    afficher_arbre_debug(racine->le_match_droit, decalage + 1);
    for(int i = 0; i < decalage; i++){
        printf("    ");
    }
    printf("%s vs %s",racine->le_competiteur_1 != NULL ? racine->le_competiteur_1->le_pseudo : "?",racine->le_competiteur_2 != NULL ? racine->le_competiteur_2->le_pseudo : "?");
    if(racine->le_vainqueur != NULL){
        printf(" -> vainqueur : %s", racine->le_vainqueur->le_pseudo);
    }
    printf("\n");
    afficher_arbre_debug(racine->le_match_gauche, decalage + 1);
}
