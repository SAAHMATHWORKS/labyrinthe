// charger_labyrinthe et selection_menu
#include <stdio.h>
#include <string.h>
#include "labyrinthe.h"

int charger_labyrinthe(char *nom_fichier, int grille[][TAILLE_MAX_GRILLE],
                       int entree[2], int *hauteur, int *largeur) {
    FILE *f = fopen(nom_fichier, "r");
    if (!f) {
        perror("Erreur ouverture fichier");
        return 0;
    }

    int l = 0;
    char ligne[TAILLE_MAX_GRILLE + 2]; // +2 pour '\n' et '\0'
    int max_largeur = 0;

    while (fgets(ligne, sizeof(ligne), f)) {
        int len = (int)strlen(ligne);

        // Si la ligne contient '\n', on retire pour simplifier
        if (len > 0 && ligne[len - 1] == '\n') {
            ligne[len - 1] = '\0';
            len--;
        }

        // Vérifier débordement hauteur
        if (l >= TAILLE_MAX_GRILLE) {
            fprintf(stderr, "Erreur: trop de lignes dans le fichier (max %d)\n", TAILLE_MAX_GRILLE);
            fclose(f);
            return 0;
        }

        // Remplir la ligne j par j en vérifiant la largeur
        for (int j = 0; j < len && j < TAILLE_MAX_GRILLE; j++) {
            if (ligne[j] == '*') grille[l][j] = 1;
            else if (ligne[j] == 'E') {
                grille[l][j] = 0;
                entree[0] = l;
                entree[1] = j;
            } else {
                // espace ou autre -> couloir
                grille[l][j] = 0;
            }
        }

        // Si la ligne était plus longue que la capacité, on signale erreur
        if (len > TAILLE_MAX_GRILLE) {
            fprintf(stderr, "Erreur: ligne %d trop longue (max %d colonnes)\n", l+1, TAILLE_MAX_GRILLE);
            fclose(f);
            return 0;
        }

        // Pour les colonnes non explicitement présentes, remplir par des murs (ou couloirs selon choix)
        if (len < TAILLE_MAX_GRILLE) {
            for (int j = len; j < TAILLE_MAX_GRILLE; j++) {
                // Option: on met 1=mur pour les colonnes après la fin de ligne,
                // mais pour sécurité on met 1 (mur) afin de ne pas créer des grands espaces inattendus.
                grille[l][j] = 1;
            }
        }

        if (len > max_largeur) max_largeur = len;
        l++;
    }

    fclose(f);

    if (l == 0) {
        fprintf(stderr, "Erreur: fichier vide ou non conforme\n");
        return 0;
    }

    *hauteur = l;
    *largeur = max_largeur;

    // Sécurité : s'assurer que largeur n'excède pas la constante
    if (*largeur > TAILLE_MAX_GRILLE) *largeur = TAILLE_MAX_GRILLE;

    return 1;
}


int selection_menu(int grille_chargee) {
    int choix;

    printf("\n=== MENU PRINCIPAL ===\n");
    printf("1. Charger un labyrinthe\n");
    printf("2. Résoudre le labyrinthe");
    if (!grille_chargee) printf(" (indisponible)");
    printf("\n3. Quitter\n");
    printf("Choix: ");

    scanf("%d", &choix);

    // Validation
    if (choix == 2 && !grille_chargee) {
        printf("Erreur: Aucun labyrinthe chargé!\n");
        return selection_menu(grille_chargee);
    }

    if (choix < 1 || choix > 3) {
        printf("Erreur: Choix invalide!\n");
        return selection_menu(grille_chargee);
    }

    return choix;
}

void menu_charger_labyrinthe(char* buf_nom_fichier, int buf_taille) {
    printf("Nom du fichier labyrinthe: ");
    scanf("%s", buf_nom_fichier);
}
