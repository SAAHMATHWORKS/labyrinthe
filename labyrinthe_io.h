#ifndef LABYRINTHE_IO_H
#define LABYRINTHE_IO_H
#include "labyrinthe.h"

int charger_labyrinthe(char *nom_fichier, int grille[][TAILLE_MAX_GRILLE],
                       int entree[2], int *hauteur, int *largeur);
int selection_menu(int grille_chargee);
void menu_charger_labyrinthe(char* buf_nom_fichier, int buf_taille);

#endif
