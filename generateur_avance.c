
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE 100

void creer_chemin(int laby[][TAILLE], int startX, int startY, int endX, int endY) {
    int x = startX, y = startY;

    while (x != endX || y != endY) {
        laby[x][y] = 0; // Chemin

        if (x < endX) x++;
        else if (x > endX) x--;
        else if (y < endY) y++;
        else if (y > endY) y--;
    }
    laby[endX][endY] = 0; // Sortie
}

int main() {
    FILE *fichier = fopen("grille1.txt", "w");
    if (!fichier) return 1;

    srand(time(NULL));
    int laby[TAILLE][TAILLE] = {0};

    // Remplir de murs
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            laby[i][j] = 1; // Mur par défaut
        }
    }

    // Créer un chemin garanti de l'entrée à la sortie
    creer_chemin(laby, 1, 1, TAILLE-2, TAILLE-2);

    // Ajouter quelques chemins alternatifs
    for (int i = 2; i < TAILLE-2; i += 3) {
        for (int j = 2; j < TAILLE-2; j += 3) {
            if (rand() % 100 < 40) { // 40% de chance d'ouvrir un chemin
                laby[i][j] = 0;
                if (i > 0) laby[i-1][j] = 0;
                if (j > 0) laby[i][j-1] = 0;
            }
        }
    }

    // Écrire dans le fichier
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            if (i == 1 && j == 1) {
                fputc('E', fichier); // Entrée
            } else if (laby[i][j] == 0) {
                fputc(' ', fichier); // Couloir
            } else {
                fputc('*', fichier); // Mur
            }
        }
        fputc('\n', fichier);
    }

    fclose(fichier);
    printf("Labyrinthe 100x100 avec solution garantie généré !\n");
    return 0;
}
