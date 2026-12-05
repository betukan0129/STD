#ifndef ARBRE_H
#define ARBRE_H


typedef struct s_competiteur {
    char* le_pseudo;
} t_competiteur;

typedef t_competiteur* a_competiteur;


typedef struct s_match {
    a_competiteur le_competiteur_1;
    a_competiteur le_competiteur_2;
    a_competiteur le_vainqueur;
    struct s_match* le_match_gauche;
    struct s_match* le_match_droit;
    struct s_match* le_match_parent;
} t_match;

typedef t_match* a_match;


a_match nouveau_match(a_match gauche, a_match droite, a_match parent);


a_match construire_arbre(int nb_tours, a_match** tableau_sortie, int* nb_matchs_sortie);


void detruire_arbre(a_match racine);


void afficher_arbre_debug(a_match racine, int decalage);

#endif // ARBRE_H
