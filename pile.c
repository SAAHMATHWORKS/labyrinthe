
#include "pile.h"
#include <stdio.h>

void pile_initialiser(int pile[][2], int taille_max) {
    pile[0][0] = taille_max;  // Taille maximale
    pile[0][1] = 0;           // Taille actuelle (vide)
}

void pile_empiler(int pile[][2], int ligne, int colonne) {
    int taille_max = pile[0][0];
    int taille_actuelle = pile[0][1];

    if (taille_actuelle < taille_max) {
        pile[taille_actuelle + 1][0] = ligne;
        pile[taille_actuelle + 1][1] = colonne;
        pile[0][1] = taille_actuelle + 1;
    }
}

void pile_depiler(int pile[][2], int *ligne, int *colonne) {
    int taille_actuelle = pile[0][1];

    if (taille_actuelle > 0) {
        *ligne = pile[taille_actuelle][0];
        *colonne = pile[taille_actuelle][1];
        pile[0][1] = taille_actuelle - 1;
    }
}

int pile_est_vide(int pile[][2]) {
    return pile[0][1] == 0;
}

int pile_taille_pile(int pile[][2]) {
    return pile[0][1];
}

void pile_haut_pile(int pile[][2], int *ligne, int *colonne) {
    int taille_actuelle = pile[0][1];

    if (taille_actuelle > 0) {
        *ligne = pile[taille_actuelle][0];
        *colonne = pile[taille_actuelle][1];
    }
}

int pile_contient(int pile[][2], int ligne, int colonne) {
    int taille_actuelle = pile[0][1];

    for (int i = 1; i <= taille_actuelle; i++) {
        if (pile[i][0] == ligne && pile[i][1] == colonne) {
            return 1;
        }
    }
    return 0;
}

void pile_copier(int pile_source[][2], int pile_copie[][2]) {
    int taille_actuelle = pile_source[0][1];

    for (int i = 0; i <= taille_actuelle; i++) {
        pile_copie[i][0] = pile_source[i][0];
        pile_copie[i][1] = pile_source[i][1];
    }
}
