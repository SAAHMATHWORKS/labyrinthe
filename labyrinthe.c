#include "labyrinthe.h"
#include "pile.h"
#include "utilitaires.h"
#include <stdio.h>

void lab_afficher_grille(int grille[][TAILLE_MAX_GRILLE], int hauteur_grille, int largeur_grille, int pile_solution[][2]) {
    for (int i = 0; i < hauteur_grille; i++) {
        for (int j = 0; j < largeur_grille; j++) {
            if (pile_solution != NULL && pile_contient(pile_solution, i, j)) {
                printf("X");
            }
            else if (grille[i][j] == 1) {
                printf("%c", 219);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int lab_est_cases_adjacentes(int case1[2], int case2[2]) {
    int diff_ligne = case1[0] - case2[0];
    int diff_colonne = case1[1] - case2[1];

    return (diff_ligne == 0 && (diff_colonne == 1 || diff_colonne == -1)) ||
           (diff_colonne == 0 && (diff_ligne == 1 || diff_ligne == -1));
}

int lab_est_une_sortie(int position[2], int grille[][TAILLE_MAX_GRILLE], int hauteur_grille, int largeur_grille) {
    int ligne = position[0];
    int colonne = position[1];

    if (grille[ligne][colonne] == 1) return 0;

    return (ligne == 0 || ligne == hauteur_grille - 1 ||
            colonne == 0 || colonne == largeur_grille - 1);
}

void lab_calculer_deplacements_possibles(int grille[][TAILLE_MAX_GRILLE], int hauteur_grille, int largeur_grille,
                                       int pos_ligne, int pos_colonne, int solution_partielle[][2],
                                       int *nb_deplacements, int deplacements[4][2]) {
    *nb_deplacements = 0;
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    for (int i = 0; i < 4; i++) {
        int new_ligne = pos_ligne + directions[i][0];
        int new_colonne = pos_colonne + directions[i][1];

        if (new_ligne < 0 || new_ligne >= hauteur_grille ||
            new_colonne < 0 || new_colonne >= largeur_grille) {
            continue;
        }

        if (grille[new_ligne][new_colonne] == 1) {
            continue;
        }

        if (pile_contient(solution_partielle, new_ligne, new_colonne)) {
            continue;
        }

        deplacements[*nb_deplacements][0] = new_ligne;
        deplacements[*nb_deplacements][1] = new_colonne;
        (*nb_deplacements)++;
    }
}

int lab_choisir_deplacement(int deplacements_possibles[][2], int nb_deplacements_possibles) {
    if (nb_deplacements_possibles == 0) return -1;
    return generer_aleatoire(0, nb_deplacements_possibles - 1);
}

int lab_resoudre_profondeur(int grille[][TAILLE_MAX_GRILLE], int hauteur_grille, int largeur_grille,
                          int entree[2], int pile_solution[][2], int debug) {
    // Pile pour stocker les chemins alternatifs avec leur contexte
    // Format: [ligne, colonne] de la case alternative
    int pile_chemins_alternatifs[TAILLE_MAX_PILE][2];
    pile_initialiser(pile_chemins_alternatifs, TAILLE_MAX_PILE);

    // Pile pour sauvegarder les états de solution au moment où on empile une alternative
    int pile_etats[TAILLE_MAX_PILE][2];
    pile_initialiser(pile_etats, TAILLE_MAX_PILE);

    pile_initialiser(pile_solution, TAILLE_MAX_PILE);
    pile_empiler(pile_solution, entree[0], entree[1]);

    int deplacements_possibles[4][2];
    int nb_deplacements;
    int iterations = 0;

    while (!pile_est_vide(pile_solution)) {
        iterations++;
        int current_ligne = -1, current_colonne = -1;
        pile_haut_pile(pile_solution, &current_ligne, &current_colonne);

        if (debug) {
            printf("\n[IT %d] Position courante : (%d,%d)\n", iterations, current_ligne, current_colonne);
        }

        int current_pos[2] = {current_ligne, current_colonne};
        if (lab_est_une_sortie(current_pos, grille, hauteur_grille, largeur_grille) &&
            !(current_ligne == entree[0] && current_colonne == entree[1])) {
            if (debug) printf("[IT %d] Sortie trouvée en (%d,%d)\n", iterations, current_ligne, current_colonne);
            return 1;
        }

        lab_calculer_deplacements_possibles(grille, hauteur_grille, largeur_grille,
                                          current_ligne, current_colonne, pile_solution,
                                          &nb_deplacements, deplacements_possibles);

        if (debug) {
            printf("[IT %d] Déplacements possibles (%d) : ", iterations, nb_deplacements);
            for (int k = 0; k < nb_deplacements; k++)
                printf("(%d,%d) ", deplacements_possibles[k][0], deplacements_possibles[k][1]);
            printf("\n");
        }

        if (nb_deplacements > 0) {
            int choix = lab_choisir_deplacement(deplacements_possibles, nb_deplacements);
            if (choix < 0 || choix >= nb_deplacements) {
                if (debug) printf("[IT %d] ERREUR: indice choix invalide = %d\n", iterations, choix);
                return 0;
            }

            int nouvelle_ligne = deplacements_possibles[choix][0];
            int nouvelle_colonne = deplacements_possibles[choix][1];

            if (debug) printf("[IT %d] Choix = %d -> (%d,%d)\n", iterations, choix, nouvelle_ligne, nouvelle_colonne);

            // CORRECTION: Sauvegarder la taille actuelle de pile_solution pour chaque alternative
            int taille_actuelle = pile_taille_pile(pile_solution);

            // Empiler les autres chemins comme alternatives, avec leur point de départ
            for (int i = 0; i < nb_deplacements; i++) {
                if (i != choix) {
                    pile_empiler(pile_chemins_alternatifs, deplacements_possibles[i][0], deplacements_possibles[i][1]);
                    pile_empiler(pile_etats, taille_actuelle, 0); // Sauvegarder la taille à ce moment
                    if (debug) printf("[IT %d] Empile alternative (%d,%d) avec état=%d\n", iterations,
                                      deplacements_possibles[i][0], deplacements_possibles[i][1], taille_actuelle);
                }
            }

            pile_empiler(pile_solution, nouvelle_ligne, nouvelle_colonne);

        } else if (!pile_est_vide(pile_chemins_alternatifs)) {
            // Récupérer une alternative et son état
            int nl = -1, nc = -1;
            pile_depiler(pile_chemins_alternatifs, &nl, &nc);

            int taille_sauvegardee = -1, dummy = -1;
            pile_depiler(pile_etats, &taille_sauvegardee, &dummy);

            if (debug) printf("[IT %d] Dépile alternative -> (%d,%d) avec état=%d\n",
                             iterations, nl, nc, taille_sauvegardee);

            // CORRECTION: Restaurer pile_solution à la taille sauvegardée
            while (pile_taille_pile(pile_solution) > taille_sauvegardee) {
                int temp_l = -1, temp_c = -1;
                pile_depiler(pile_solution, &temp_l, &temp_c);
                if (debug) printf("[IT %d] Dépile solution -> enlève (%d,%d)\n", iterations, temp_l, temp_c);
            }

            // Empiler la nouvelle position alternative
            pile_empiler(pile_solution, nl, nc);
            if (debug) printf("[IT %d] Empile nouvelle position depuis alternative (%d,%d)\n", iterations, nl, nc);

        } else {
            if (debug) printf("[IT %d] Plus d'alternatives - fin\n", iterations);
            break;
        }

        if (iterations > (TAILLE_MAX_GRILLE * TAILLE_MAX_GRILLE * 5)) {
            if (debug) printf("[IT %d] STOP: iteration trop élevée\n", iterations);
            break;
        }
    }

    if (debug) printf("[FIN] Aucune solution trouvée après %d itérations\n", iterations);
    return 0;
}
