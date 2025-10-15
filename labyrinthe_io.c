#include <stdio.h>
#include <string.h>
#include "labyrinthe.h"

int charger_labyrinthe(char *nom_fichier, int grille[][TAILLE_MAX_GRILLE],
                       int entree[2], int *hauteur, int *largeur) {
    FILE *f = fopen(nom_fichier, "r");
    if (!f) return 0;

    int l = 0, c;
    char ligne[TAILLE_MAX_GRILLE];
    while (fgets(ligne, TAILLE_MAX_GRILLE, f)) {
        for (c = 0; ligne[c] && ligne[c] != '\n'; c++) {
            if (ligne[c] == '*') grille[l][c] = 1;
            else if (ligne[c] == 'E') {
                grille[l][c] = 0;
                entree[0] = l;
                entree[1] = c;
            } else grille[l][c] = 0;
        }
        l++;
    }

    *hauteur = l;
    *largeur = c;
    fclose(f);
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
