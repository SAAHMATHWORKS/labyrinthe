#include <stdio.h>
#include "labyrinthe.h"
#include "labyrinthe_io.h"
#include "pile.h"

int main() {
    int grille[TAILLE_MAX_GRILLE][TAILLE_MAX_GRILLE];
    int entree[2], hauteur, largeur;
    int pile_solution[TAILLE_MAX_PILE][2];
    char nom_fichier[100];
    int grille_chargee = 0;

    printf("=== RESOLUTION DE LABYRINTHE ===\n");

    while (1) {
        int choix = selection_menu(grille_chargee);

        switch (choix) {
            case 1: // Charger labyrinthe
                menu_charger_labyrinthe(nom_fichier, 100);
                if (charger_labyrinthe(nom_fichier, grille, entree, &hauteur, &largeur)) {
                    grille_chargee = 1;
                    printf("[CHECK] entree = (%d,%d) hauteur=%d largeur=%d\n", entree[0], entree[1], hauteur, largeur);
                    printf("Labyrinthe chargé avec succès! (%dx%d)\n", hauteur, largeur);
                    printf("Entrée position: (%d, %d)\n", entree[0], entree[1]);

                    // Afficher le labyrinthe initial
                    printf("\nLabyrinthe initial:\n");
                    lab_afficher_grille(grille, hauteur, largeur, pile_solution);
                } else {
                    printf("Erreur lors du chargement du fichier!\n");
                }
                break;

            case 2: // Résoudre
                if (grille_chargee) {
                    pile_initialiser(pile_solution, TAILLE_MAX_PILE);

                    printf("\nRésolution en cours...\n");
                    if (lab_resoudre_profondeur(grille, hauteur, largeur, entree, pile_solution, 0)) {
                        printf("\n✅ SOLUTION TROUVÉE!\n");
                        lab_afficher_grille(grille, hauteur, largeur, pile_solution);
                    } else {
                        printf("\n❌ AUCUNE SOLUTION TROUVÉE\n");
                    }
                }
                break;

            case 3: // Quitter
                printf("Au revoir!\n");
                return 0;
        }
    }

    return 0;
}
