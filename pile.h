
#ifndef PILE_H
#define PILE_H

#define TAILLE_MAX_PILE 1000

void pile_initialiser(int pile[][2], int taille_max);
void pile_empiler(int pile[][2], int ligne, int colonne);
void pile_depiler(int pile[][2], int *ligne, int *colonne);
int pile_est_vide(int pile[][2]);
int pile_taille_pile(int pile[][2]);
void pile_haut_pile(int pile[][2], int *ligne, int *colonne);
int pile_contient(int pile[][2], int ligne, int colonne);
void pile_copier(int pile_source[][2], int pile_copie[][2]);

#endif
