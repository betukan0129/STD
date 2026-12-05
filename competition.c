#include <stdlib.h>
#include <string.h>
#include "competition.h"

a_competition nouvelle_competition(int nb_tours){
    a_competition res = malloc(sizeof(t_competition));
    res->le_nb_tours = nb_tours;
    res->la_racine = construire_arbre(nb_tours, &(res->les_matchs), &(res->le_nb_matchs));
    res->le_nb_max_participants = 1 << nb_tours; /* 2^nb_tours */
    res->les_competiteurs = malloc(res->le_nb_max_participants * sizeof(a_competiteur));
    res->le_nb_inscrits = 0;
    res->l_etat = OUVERTE;
    return res;
}

void finaliser_competition(a_competition* ceci){
    for(int i = 0; i < (*ceci)->le_nb_inscrits; i++){
        detruire_competiteur(&((*ceci)->les_competiteurs[i]));
    }
    free((*ceci)->les_competiteurs);
    detruire_arbre((*ceci)->la_racine);
    free((*ceci)->les_matchs);
    free(*ceci);
    *ceci = NULL;
}

int pseudo_deja_utilise(a_competition ceci, char* pseudo){
    for(int i = 0; i < ceci->le_nb_inscrits; i++){
        if(strcmp(ceci->les_competiteurs[i]->le_pseudo, pseudo) == 0){
            return 1;
        }
    }
    return 0;
}

int ajouter_competiteur(a_competition ceci, char* pseudo){
    if(ceci->l_etat != OUVERTE){
        return 0;
    }
    if(ceci->le_nb_inscrits >= ceci->le_nb_max_participants){
        return 0;
    }
    if(pseudo_deja_utilise(ceci, pseudo)){
        return 0;
    }
    ceci->les_competiteurs[ceci->le_nb_inscrits] = nouveau_competiteur(pseudo);
    ceci->le_nb_inscrits++;
    if(ceci->le_nb_inscrits == ceci->le_nb_max_participants){
        fermer_competition(ceci); /* fermeture automatique quand complet */
    }
    return 1;
}

/* inverse les bits de "valeur" sur "nb_bits" bits.
   ex : bit_reverse(1, 2) = 2 (01 -> 10), bit_reverse(2, 2) = 1 (10 -> 01).
   sert à construire un ordre de remplissage qui "saute" d'une moitié
   de l'arbre à l'autre plutôt que de remplir feuille par feuille. */
static int bit_reverse(int valeur, int nb_bits){
    int resultat = 0;
    for(int i = 0; i < nb_bits; i++){
        resultat = (resultat << 1) | (valeur & 1);
        valeur >>= 1;
    }
    return resultat;
}

void repartir_inscrits(a_competition ceci){
    int nb_feuilles = ceci->le_nb_max_participants / 2;
    int nb_bits = ceci->le_nb_tours - 1;

    /* on récupère les feuilles dans l'ordre gauche -> droite */
    a_match* feuilles = malloc(nb_feuilles * sizeof(a_match));
    int indice_feuille = 0;
    for(int i = 0; i < ceci->le_nb_matchs; i++){
        a_match m = ceci->les_matchs[i];
        if(m->le_match_gauche == NULL && m->le_match_droit == NULL){
            feuilles[indice_feuille] = m;
            indice_feuille++;
        }
    }

    /* on place les inscrits en deux passages ("vagues") :
       - la 1ere vague donne un 1er competiteur a chaque feuille,
         dans un ordre qui alterne entre les deux moities de l'arbre
         (grace a bit_reverse) plutot que de remplir feuille 0, 1, 2...
       - la 2eme vague donne un 2eme competiteur, en reprenant le meme
         ordre, pour que les "byes" restants (une seule place remplie)
         se repartissent sur toute la largeur de l'arbre plutot que
         d'un seul cote. */
    for(int i = 0; i < ceci->le_nb_inscrits; i++){
        int vague = i / nb_feuilles;
        int rang_dans_vague = i % nb_feuilles;
        int indice_leaf = bit_reverse(rang_dans_vague, nb_bits);
        a_match feuille = feuilles[indice_leaf];
        if(vague == 0){
            feuille->le_competiteur_1 = ceci->les_competiteurs[i];
        }else{
            feuille->le_competiteur_2 = ceci->les_competiteurs[i];
        }
    }

    free(feuilles);
}

/* résout les byes récursivement, en partant des feuilles.
   retourne un code qui dit ce que le sous-arbre enraciné en m produit :
   0 = rien (personne inscrit de ce côté) ;
   1 = un vainqueur déterminé automatiquement (m->le_vainqueur est rempli,
       et déjà propagé au parent) ;
   2 = un vrai match reste en attente quelque part dans ce sous-arbre :
       on ne doit RIEN décider automatiquement plus haut tant que ce
       match n'a pas de résultat. */
static int resoudre_byes_match(a_match m){
    int etat;
    if(m->le_match_gauche == NULL){
        /* feuille : competiteur_1/competiteur_2 déjà remplis (ou pas)
           par repartir_inscrits */
        if(m->le_competiteur_1 != NULL && m->le_competiteur_2 != NULL){
            etat = 2; /* vrai match du premier tour, en attente */
        }else if(m->le_competiteur_1 == NULL && m->le_competiteur_2 == NULL){
            etat = 0; /* personne ici */
        }else{
            m->le_vainqueur = (m->le_competiteur_1 != NULL) ? m->le_competiteur_1 : m->le_competiteur_2;
            etat = 1;
        }
    }else{
        int etat_gauche = resoudre_byes_match(m->le_match_gauche);
        int etat_droit = resoudre_byes_match(m->le_match_droit);
        if(etat_gauche == 2 || etat_droit == 2){
            /* un vrai match n'est pas encore joué plus bas : impossible
               de décider quoi que ce soit ici pour l'instant */
            etat = 2;
        }else{
            int nb_valeurs = (etat_gauche == 1 ? 1 : 0) + (etat_droit == 1 ? 1 : 0);
            if(nb_valeurs == 0){
                etat = 0; /* rien des deux côtés */
            }else if(nb_valeurs == 2){
                /* les deux côtés ont produit un compétiteur : c'est un
                   vrai match à jouer ici, pas un bye */
                etat = 2;
            }else{
                /* un seul côté a produit un compétiteur : bye automatique */
                m->le_vainqueur = (m->le_competiteur_1 != NULL) ? m->le_competiteur_1 : m->le_competiteur_2;
                etat = 1;
            }
        }
    }
    if(etat == 1 && m->le_match_parent != NULL){
        propager_vainqueur(m);
    }
    return etat;
}

void resoudre_byes(a_competition ceci){
    resoudre_byes_match(ceci->la_racine);
}

void fermer_competition(a_competition ceci){
    if(ceci->l_etat != OUVERTE){
        return;
    }
    repartir_inscrits(ceci);
    resoudre_byes(ceci);
    ceci->l_etat = FERMEE;
    if(ceci->la_racine->le_vainqueur != NULL){
        ceci->l_etat = TERMINEE; /* cas extrême : un seul inscrit, par exemple */
    }
}

int enregistrer_resultat_competition(a_competition ceci, a_match match, a_competiteur vainqueur){
    if(ceci->l_etat != FERMEE){
        return 0;
    }
    int ok = enregistrer_resultat(match, vainqueur);
    if(ok && ceci->la_racine->le_vainqueur != NULL){
        ceci->l_etat = TERMINEE;
    }
    return ok;
}
