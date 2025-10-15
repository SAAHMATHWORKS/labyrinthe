#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE 100

int main() {
    FILE *fichier = fopen("labyrinthe100x100.txt", "w");
    if (!fichier) {
        printf("Erreur création fichier\n");
        return 1;
    }

    srand(time(NULL));

    // Générer un labyrinthe basique avec un chemin
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            // Bordures
            if (i == 0 || i == TAILLE-1 || j == 0 || j == TAILLE-1) {
                fputc('*', fichier);
            }
            // Entrée en (1,1)
            else if (i == 1 && j == 1) {
                fputc('E', fichier);
            }
            // Sortie en (TAILLE-2, TAILLE-2)
            else if (i == TAILLE-2 && j == TAILLE-2) {
                fputc(' ', fichier); // Case vide qui sera une sortie
            }
            // Créer un chemin sinueux
            else if ((i % 2 == 1 && j % 2 == 1) ||
                     (rand() % 100 < 70)) { // 70% de cases vides
                fputc(' ', fichier);
            } else {
                fputc('*', fichier);
            }
        }
        fputc('\n', fichier);
    }

    fclose(fichier);
    printf("Labyrinthe 100x100 généré dans 'labyrinthe100x100.txt'\n");
    return 0;
}
