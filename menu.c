#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "affichage.h"
#include "sauvegarde.h"

int lire_entier_securise(char* message, int min, int max){
    char ligne[100];
    long valeur;
    char* fin;
    int ok;

    do{
        printf("%s", message);
        if(fgets(ligne, sizeof(ligne), stdin) == NULL){
            /* plus rien a lire (fin de flux) : on arrete proprement
               plutot que de boucler indefiniment sur une entree vide */
            printf("\nFin de l'entree, fermeture du programme.\n");
            exit(0);
        }

        valeur = strtol(ligne, &fin, 10);
        /* fin == ligne : aucun chiffre lu du tout */
        while(*fin == ' ' || *fin == '\t'){
            fin++;
        }
        /* il ne doit rester que la fin de ligne apres le nombre,
           sinon il y a du texte en trop (ex: "3abc") */
        ok = (fin != ligne) && (*fin == '\n' || *fin == '\0')
             && (valeur >= min) && (valeur <= max);

        if(!ok){
            printf("Entree invalide (un nombre entre %d et %d est attendu), reessayez.\n", min, max);
        }
    }while(!ok);

    return (int)valeur;
}

void lire_chaine_securisee(char* message, char* dans, int taille_max){
    printf("%s", message);
    if(fgets(dans, taille_max, stdin) == NULL){
        printf("\nFin de l'entree, fermeture du programme.\n");
        exit(0);
    }
    dans[strcspn(dans, "\n")] = '\0'; /* enlever le retour a la ligne */
}

static void menu_inscription(a_competition ceci){
    char pseudo[100];
    lire_chaine_securisee("Pseudo : ", pseudo, sizeof(pseudo));
    if(ajouter_competiteur(ceci, pseudo)){
        printf("Inscription reussie.\n");
    }else{
        printf("Inscription refusee (pseudo deja pris, competition pleine ou fermee).\n");
    }
}

static void menu_resultat(a_competition ceci){
    int nb_affiches = 0;
    printf("Matchs en attente :\n");
    for(int i = 0; i < ceci->le_nb_matchs; i++){
        a_match m = ceci->les_matchs[i];
        if(m->le_competiteur_1 != NULL && m->le_competiteur_2 != NULL && m->le_vainqueur == NULL){
            printf("  %d : %s vs %s\n", i, m->le_competiteur_1->le_pseudo, m->le_competiteur_2->le_pseudo);
            nb_affiches++;
        }
    }
    if(nb_affiches == 0){
        printf("Aucun match jouable pour l'instant.\n");
        return;
    }

    int indice = lire_entier_securise("Numero du match : ", 0, ceci->le_nb_matchs - 1);
    a_match m = ceci->les_matchs[indice];
    if(m->le_competiteur_1 == NULL || m->le_competiteur_2 == NULL || m->le_vainqueur != NULL){
        printf("Ce match n'est pas jouable actuellement.\n");
        return;
    }

    printf("1. %s   2. %s\n", m->le_competiteur_1->le_pseudo, m->le_competiteur_2->le_pseudo);
    int choix = lire_entier_securise("Qui a gagne (1 ou 2) : ", 1, 2);
    a_competiteur vainqueur = (choix == 1) ? m->le_competiteur_1 : m->le_competiteur_2;

    if(enregistrer_resultat_competition(ceci, m, vainqueur)){
        printf("Resultat enregistre.\n");
    }else{
        printf("Erreur lors de l'enregistrement (la competition n'est peut-etre pas FERMEE).\n");
    }
}

void menu_principal(void){
    a_competition ma_competition = NULL;
    int choix;

    do{
        printf("\n1. Configurer\n");
        printf("2. Ajouter un competiteur\n");
        printf("3. Enregistrer un resultat\n");
        printf("4. Afficher debug\n");
        printf("0. Quitter\n");
        choix = lire_entier_securise("Choix : ", 0, 4);

        switch(choix){
            case 1:
                if(ma_competition != NULL){
                    finaliser_competition(&ma_competition);
                    printf("Ancienne competition supprimee.\n");
                }
                {
                    int nb_tours = lire_entier_securise("Nombre de tours : ", 1, 10);
                    ma_competition = nouvelle_competition(nb_tours);
                    printf("Nouvelle competition creee (%d tours, %d participants max).\n",
                        nb_tours, ma_competition->le_nb_max_participants);
                }
                break;

            case 2:
                if(ma_competition == NULL){
                    printf("Erreur : configurez d'abord une competition (option 1).\n");
                }else{
                    menu_inscription(ma_competition);
                }
                break;

            case 3:
                if(ma_competition == NULL){
                    printf("Erreur : configurez d'abord une competition (option 1).\n");
                }else{
                    menu_resultat(ma_competition);
                }
                break;

            case 4:
                if(ma_competition == NULL){
                    printf("Erreur : configurez d'abord une competition (option 1).\n");
                }else{
                    afficher_debug(ma_competition);
                }
                break;
        }
    }while(choix != 0);

    if(ma_competition != NULL){
        finaliser_competition(&ma_competition);
    }
}
