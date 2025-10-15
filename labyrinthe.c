#include "labyrinthe.h"
#include "pile.h"
#include "utilitaires.h"
#include <stdio.h>

void lab_afficher_grille(int grille[][TAILLE_MAX_GRILLE], int hauteur_grille, int largeur_grille, int pile_solution[][2]) {
    /**
     * Fonction: LAB_AFFICHER_GRILLE
     * Description: Affiche la grille du labyrinthe dans la console.
     * Pour afficher un mur, on utilise le caractère ayant pour code ASCII 219.
     * Si une solution est fournie, on identifie les cases solution par des 'X'.
     */
    for (int i = 0; i < hauteur_grille; i++) {
        for (int j = 0; j < largeur_grille; j++) {
            // Vérifier si cette case fait partie de la solution
            if (pile_solution != NULL && pile_contient(pile_solution, i, j)) {
                printf("X"); // Case solution
            }
            // Afficher mur (code ASCII 219) ou couloir
            else if (grille[i][j] == 1) {
                printf("%c", 219); // Mur - caractère bloc ■
            } else {
                printf(" "); // Couloir
            }
        }
        printf("\n");
    }
}

int lab_est_cases_adjacentes(int case1[2], int case2[2]) {
    // Vérifie si les cases sont adjacentes
    int diff_ligne = case1[0] - case2[0];
    int diff_colonne = case1[1] - case2[1];

    return (diff_ligne == 0 && (diff_colonne == 1 || diff_colonne == -1)) ||
           (diff_colonne == 0 && (diff_ligne == 1 || diff_ligne == -1));
}

int lab_est_une_sortie(int position[2], int grille[][TAILLE_MAX_GRILLE], int hauteur_grille, int largeur_grille) {
    int ligne = position[0];
    int colonne = position[1];

    // Vérifie si c'est sur le bord ET que c'est un couloir (pas un mur)
    if (grille[ligne][colonne] == 1) return 0; // C'est un mur

    return (ligne == 0 || ligne == hauteur_grille - 1 ||
            colonne == 0 || colonne == largeur_grille - 1);
}

void lab_calculer_deplacements_possibles(int grille[][TAILLE_MAX_GRILLE], int hauteur_grille, int largeur_grille,
                                       int pos_ligne, int pos_colonne, int solution_partielle[][2],
                                       int *nb_deplacements, int deplacements[4][2]) {
    *nb_deplacements = 0;
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; // Haut, Bas, Gauche, Droite

    for (int i = 0; i < 4; i++) {
        int new_ligne = pos_ligne + directions[i][0];
        int new_colonne = pos_colonne + directions[i][1];

        // Vérifie les limites
        if (new_ligne < 0 || new_ligne >= hauteur_grille ||
            new_colonne < 0 || new_colonne >= largeur_grille) {
            continue;
        }

        // Vérifie que ce n'est pas un mur
        if (grille[new_ligne][new_colonne] == 1) {
            continue;
        }

        // Vérifie que la case n'est pas déjà dans la solution partielle
        if (pile_contient(solution_partielle, new_ligne, new_colonne)) {
            continue;
        }

        // Déplacement valide trouvé
        deplacements[*nb_deplacements][0] = new_ligne;
        deplacements[*nb_deplacements][1] = new_colonne;
        (*nb_deplacements)++;
    }
}

// ⚠️ UNE SEULE DÉFINITION DE CETTE FONCTION !
int lab_choisir_deplacement(int deplacements_possibles[][2], int nb_deplacements_possibles) {
    if (nb_deplacements_possibles == 0) return -1;
    return generer_aleatoire(0, nb_deplacements_possibles - 1);
}

int lab_resoudre_profondeur(int grille[][TAILLE_MAX_GRILLE], int hauteur_grille, int largeur_grille,
                          int entree[2], int pile_solution[][2], int debug) {
    // ALGORITHME PRINCIPAL - PAGE 10 du TP
    int pile_chemins_alternatifs[TAILLE_MAX_PILE][2];
    pile_initialiser(pile_chemins_alternatifs, TAILLE_MAX_PILE);

    // Initialiser la pile solution
    pile_initialiser(pile_solution, TAILLE_MAX_PILE);
    pile_empiler(pile_solution, entree[0], entree[1]);

    int deplacements_possibles[4][2];
    int nb_deplacements;

    while (!pile_est_vide(pile_solution)) {
        if (debug) {
            printf("\n--- État actuel ---\n");
            lab_afficher_grille(grille, hauteur_grille, largeur_grille, pile_solution);
            printf("-------------------\n");
        }

        // Récupère la position actuelle
        int current_ligne, current_colonne;
        pile_haut_pile(pile_solution, &current_ligne, &current_colonne);

        // Vérifie si on est sur une sortie
        int current_pos[2] = {current_ligne, current_colonne};
        if (lab_est_une_sortie(current_pos, grille, hauteur_grille, largeur_grille) &&
            !(current_ligne == entree[0] && current_colonne == entree[1])) {
            return 1; // Solution trouvée !
        }

        // Calcule les déplacements possibles
        lab_calculer_deplacements_possibles(grille, hauteur_grille, largeur_grille,
                                          current_ligne, current_colonne, pile_solution,
                                          &nb_deplacements, deplacements_possibles);

        if (nb_deplacements > 0) {
            // Choisit un déplacement
            int choix = lab_choisir_deplacement(deplacements_possibles, nb_deplacements);
            int nouvelle_ligne = deplacements_possibles[choix][0];
            int nouvelle_colonne = deplacements_possibles[choix][1];

            // Ajoute à la solution
            pile_empiler(pile_solution, nouvelle_ligne, nouvelle_colonne);

            // Ajoute les autres déplacements aux alternatives
            for (int i = 0; i < nb_deplacements; i++) {
                if (i != choix) {
                    pile_empiler(pile_chemins_alternatifs, deplacements_possibles[i][0], deplacements_possibles[i][1]);
                }
            }
        } else if (!pile_est_vide(pile_chemins_alternatifs)) {
            // Backtracking : prend un chemin alternatif
            int nouvelle_position[2];
            pile_depiler(pile_chemins_alternatifs, &nouvelle_position[0], &nouvelle_position[1]);

            // Dépile jusqu'à trouver une case adjacente
            while (!pile_est_vide(pile_solution)) {
                int haut_ligne, haut_colonne;
                pile_haut_pile(pile_solution, &haut_ligne, &haut_colonne);
                int haut_pos[2] = {haut_ligne, haut_colonne};

                if (lab_est_cases_adjacentes(haut_pos, nouvelle_position)) {
                    break;
                }
                pile_depiler(pile_solution, &haut_ligne, &haut_colonne);
            }

            // Ajoute la nouvelle position
            pile_empiler(pile_solution, nouvelle_position[0], nouvelle_position[1]);
        } else {
            // Plus de chemins possibles
            break;
        }
    }

    return 0; // Aucune solution trouvée
}
