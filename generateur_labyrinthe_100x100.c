#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE 100

int main() {
    FILE *fichier = fopen("grille1.txt", "w");
    if (!fichier) {
        printf("Erreur création fichier\n");
        return 1;
    }

    srand(time(NULL));

    // Initialiser toute la grille avec des murs
    int grille[TAILLE][TAILLE];
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            grille[i][j] = 1; // Mur
        }
    }

    // Créer un chemin GARANTI de (1,1) à (98,99)
    // Stratégie: chemin en escalier (snake pattern)
    int ligne = 1, colonne = 1;

    grille[ligne][colonne] = 0; // Marquer l'entrée

    // Descendre jusqu'à la ligne 98
    while (ligne < 98) {
        ligne++;
        grille[ligne][colonne] = 0;
    }

    // Aller à droite jusqu'à la colonne 99
    while (colonne < 99) {
        colonne++;
        grille[ligne][colonne] = 0;
    }

    printf("✅ Chemin principal créé: (1,1) -> (98,1) -> (98,99)\n");

    // Ajouter des ramifications aléatoires pour complexifier
    // Parcourir le chemin principal et créer des branches
    for (int iter = 0; iter < 500; iter++) {
        // Choisir un point aléatoire sur le chemin principal
        int start_l = 1 + rand() % 97;
        int start_c = (start_l < 98) ? 1 : (1 + rand() % 98);

        // Créer une branche de 3-15 cases
        int longueur = 3 + rand() % 13;
        int cl = start_l, cc = start_c;

        for (int b = 0; b < longueur; b++) {
            // Direction aléatoire
            int dir = rand() % 4;
            int nl = cl, nc = cc;

            switch(dir) {
                case 0: nl--; break; // Haut
                case 1: nl++; break; // Bas
                case 2: nc--; break; // Gauche
                case 3: nc++; break; // Droite
            }

            // Vérifier les limites (rester à l'intérieur, pas sur les bords)
            if (nl >= 1 && nl < TAILLE - 1 && nc >= 1 && nc < TAILLE - 1) {
                grille[nl][nc] = 0;
                cl = nl;
                cc = nc;
            }
        }
    }

    printf("✅ %d ramifications ajoutées\n", 500);

    // Écrire la grille dans le fichier
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            // Bordures
            if (i == 0 || i == TAILLE - 1 || j == 0 || j == TAILLE - 1) {
                if (i == 1 && j == 1) {
                    fputc('E', fichier); // Entrée
                } else if (i == TAILLE - 2 && j == TAILLE - 1) {
                    fputc(' ', fichier); // Sortie
                } else {
                    fputc('*', fichier);
                }
            }
            // Intérieur
            else if (i == 1 && j == 1) {
                fputc('E', fichier);
            } else if (grille[i][j] == 0) {
                fputc(' ', fichier); // Couloir
            } else {
                fputc('*', fichier); // Mur
            }
        }
        fputc('\n', fichier);
    }

    fclose(fichier);
    printf("✅ Labyrinthe 100x100 généré dans 'grille1.txt'\n");
    printf("   Entrée: (1,1) -> Sortie: (98,99)\n");
    printf("   Chemin garanti avec ramifications!\n");
    return 0;
}
