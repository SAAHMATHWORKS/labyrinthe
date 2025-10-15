#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE 100

// Fonction pour mélanger un tableau (algorithme Fisher-Yates)
void melanger(int tableau[][2], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp0 = tableau[i][0];
        int temp1 = tableau[i][1];
        tableau[i][0] = tableau[j][0];
        tableau[i][1] = tableau[j][1];
        tableau[j][0] = temp0;
        tableau[j][1] = temp1;
    }
}

int main() {
    FILE *fichier = fopen("grille1.txt", "w");
    if (!fichier) {
        printf("Erreur création fichier\n");
        return 1;
    }

    srand(time(NULL));

    // Initialiser la grille avec tous les murs
    int grille[TAILLE][TAILLE];
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            grille[i][j] = 1; // Mur
        }
    }

    // Créer un chemin garanti de l'entrée à la sortie
    int current_i = 1, current_j = 1;
    int sortie_i = TAILLE - 2, sortie_j = TAILLE - 1;

    grille[current_i][current_j] = 0; // Entrée

    // Parcours aléatoire vers la sortie (random walk avec biais)
    while (current_i != sortie_i || current_j != sortie_j) {
        grille[current_i][current_j] = 0; // Marquer comme couloir

        // Directions possibles (haut, bas, gauche, droite)
        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        melanger(directions, 4);

        int moved = 0;
        for (int d = 0; d < 4; d++) {
            int new_i = current_i + directions[d][0];
            int new_j = current_j + directions[d][1];

            // Vérifier les limites (rester à l'intérieur sauf pour la sortie)
            if (new_i < 1 || new_i >= TAILLE - 1 || new_j < 1 || new_j >= TAILLE) {
                if (new_i == sortie_i && new_j == sortie_j) {
                    current_i = new_i;
                    current_j = new_j;
                    moved = 1;
                    break;
                }
                continue;
            }

            // Biais vers la sortie (70% du temps, se rapprocher de la sortie)
            if (rand() % 100 < 70) {
                if (new_i > current_i && new_i <= sortie_i) {
                    current_i = new_i;
                    current_j = new_j;
                    moved = 1;
                    break;
                } else if (new_j > current_j && new_j <= sortie_j) {
                    current_i = new_i;
                    current_j = new_j;
                    moved = 1;
                    break;
                }
            }

            // Sinon, mouvement aléatoire
            current_i = new_i;
            current_j = new_j;
            moved = 1;
            break;
        }

        if (!moved) {
            // Si bloqué, se déplacer directement vers la sortie
            if (current_i < sortie_i) current_i++;
            else if (current_j < sortie_j) current_j++;
        }
    }

    grille[sortie_i][sortie_j] = 0; // Sortie

    // Ajouter des couloirs supplémentaires pour rendre le labyrinthe moins trivial
    for (int i = 1; i < TAILLE - 1; i++) {
        for (int j = 1; j < TAILLE - 1; j++) {
            if (grille[i][j] == 1 && rand() % 100 < 30) {
                // 30% de chance de transformer un mur en couloir
                grille[i][j] = 0;
            }
        }
    }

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
            } else {
                // Intérieur
                if (i == 1 && j == 1) {
                    fputc('E', fichier);
                } else if (grille[i][j] == 0) {
                    fputc(' ', fichier); // Couloir
                } else {
                    fputc('*', fichier); // Mur
                }
            }
        }
        fputc('\n', fichier);
    }

    fclose(fichier);
    printf("✅ Labyrinthe 100x100 généré dans 'grille1.txt' avec chemin garanti!\n");
    printf("   Entrée: (1,1) -> Sortie: (98,99)\n");
    return 0;
}
