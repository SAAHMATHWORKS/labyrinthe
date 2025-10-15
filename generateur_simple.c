#include <stdio.h>
#include <stdlib.h>

#define TAILLE 10

int main() {
    FILE *fichier = fopen("grille1.txt", "w");
    if (!fichier) {
        printf("Erreur création fichier\n");
        return 1;
    }

    // Créer un labyrinthe simple 10x10 avec chemin en L
    // Entrée: (1,1), Sortie: (8,9) sur le bord droit
    // Chemin: descendre de (1,1) à (8,1), puis aller à droite vers (8,9)

    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            // Bordures
            if (i == 0 || i == TAILLE - 1 || j == 0 || j == TAILLE - 1) {
                if (i == 1 && j == 1) {
                    fputc('E', fichier); // Entrée sur le bord
                } else if (i == 8 && j == TAILLE - 1) {
                    fputc(' ', fichier); // Sortie
                } else {
                    fputc('*', fichier);
                }
            }
            // Entrée intérieure
            else if (i == 1 && j == 1) {
                fputc('E', fichier);
            }
            // Chemin vertical: colonne 1, de ligne 1 à ligne 8
            else if (j == 1 && i >= 1 && i <= 8) {
                fputc(' ', fichier);
            }
            // Chemin horizontal: ligne 8, de colonne 1 à colonne 9
            else if (i == 8 && j >= 1 && j <= 9) {
                fputc(' ', fichier);
            }
            // Ajouter quelques couloirs supplémentaires (optionnel)
            else if ((i == 3 && j >= 1 && j <= 4) ||
                     (i == 5 && j >= 5 && j <= 7)) {
                fputc(' ', fichier);
            }
            // Murs partout ailleurs
            else {
                fputc('*', fichier);
            }
        }
        fputc('\n', fichier);
    }

    fclose(fichier);
    printf("✅ Labyrinthe simple 10x10 généré dans 'grille1.txt'\n");
    printf("   Chemin en L: (1,1) -> bas -> (8,1) -> droite -> (8,9)\n");
    printf("\n");

    // Afficher le labyrinthe généré
    printf("Aperçu du labyrinthe:\n");
    FILE *f = fopen("grille1.txt", "r");
    if (f) {
        char ligne[20];
        while (fgets(ligne, sizeof(ligne), f)) {
            for (int i = 0; ligne[i] != '\0'; i++) {
                if (ligne[i] == '*') printf("%c", 219);
                else printf("%c", ligne[i]);
            }
        }
        fclose(f);
    }

    return 0;
}
