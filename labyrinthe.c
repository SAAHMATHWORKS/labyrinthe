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
    int diff_ligne = case1[0] - case2[0];        // Différence verticale
    int diff_colonne = case1[1] - case2[1];      // Différence horizontale

    // Adjacence horizontale : même ligne, colonne voisine
    // diff_ligne == 0 ET diff_colonne == ±1
    // OU
    // Adjacence verticale : même colonne, ligne voisine  
    // diff_colonne == 0 ET diff_ligne == ±1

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
    
    // UNE SEULE pile pour les chemins alternatifs
    int pile_chemins_alternatifs[TAILLE_MAX_PILE][2];
    pile_initialiser(pile_chemins_alternatifs, TAILLE_MAX_PILE);
    pile_initialiser(pile_solution, TAILLE_MAX_PILE);
    
    // Empiler l'entrée dans la solution
    pile_empiler(pile_solution, entree[0], entree[1]);

    int deplacements_possibles[4][2];
    int nb_deplacements;
    int peut_deplacer = 1;
    int solution_trouvee = 0;

    // Boucle principale
    while (peut_deplacer && !solution_trouvee) {
        
        // Obtenir la position actuelle (sommet de pile_solution)
        int pos_actuelle[2];
        pile_haut_pile(pile_solution, &pos_actuelle[0], &pos_actuelle[1]);

        if (debug) {
            printf("\n=== Position actuelle: (%d, %d) ===\n", pos_actuelle[0], pos_actuelle[1]);
            lab_afficher_grille(grille, hauteur_grille, largeur_grille, pile_solution);
        }

        // Vérifier si c'est une sortie (mais pas l'entrée)
        if (lab_est_une_sortie(pos_actuelle, grille, hauteur_grille, largeur_grille)) {
            if (pos_actuelle[0] != entree[0] || pos_actuelle[1] != entree[1]) {
                solution_trouvee = 1;
                break;
            }
        }

        // Calculer les déplacements possibles
        lab_calculer_deplacements_possibles(grille, hauteur_grille, largeur_grille,
                                          pos_actuelle[0], pos_actuelle[1], 
                                          pile_solution,
                                          &nb_deplacements, deplacements_possibles);

        if (debug) {
            printf("Déplacements possibles: %d\n", nb_deplacements);
            for (int i = 0; i < nb_deplacements; i++) {
                printf("  - (%d, %d)\n", deplacements_possibles[i][0], deplacements_possibles[i][1]);
            }
        }

        if (nb_deplacements > 0) {
            // Choisir un déplacement au hasard
            int choix = lab_choisir_deplacement(deplacements_possibles, nb_deplacements);
            
            // Empiler le déplacement choisi dans la solution
            pile_empiler(pile_solution, 
                        deplacements_possibles[choix][0], 
                        deplacements_possibles[choix][1]);

            if (debug) {
                printf("Choix: (%d, %d)\n", 
                       deplacements_possibles[choix][0], 
                       deplacements_possibles[choix][1]);
            }

            // Empiler les AUTRES déplacements dans pile_chemins_alternatifs
            for (int i = 0; i < nb_deplacements; i++) {
                if (i != choix) {
                    pile_empiler(pile_chemins_alternatifs, 
                                deplacements_possibles[i][0], 
                                deplacements_possibles[i][1]);
                    
                    if (debug) {
                        printf("Alternative empilée: (%d, %d)\n", 
                               deplacements_possibles[i][0], 
                               deplacements_possibles[i][1]);
                    }
                }
            }

        } else if (!pile_est_vide(pile_chemins_alternatifs)) {
            // Aucun déplacement possible, mais il reste des alternatives
            
            // Dépiler une alternative
            int nouvelle_position[2];
            pile_depiler(pile_chemins_alternatifs, 
                        &nouvelle_position[0], 
                        &nouvelle_position[1]);

            if (debug) {
                printf("Retour arrière vers: (%d, %d)\n", 
                       nouvelle_position[0], nouvelle_position[1]);
            }

            // Dépiler de pile_solution jusqu'à trouver une case adjacente
            int case_courante[2];
            pile_haut_pile(pile_solution, &case_courante[0], &case_courante[1]);
            
            while (!lab_est_cases_adjacentes(case_courante, nouvelle_position)) {
                pile_depiler(pile_solution, &case_courante[0], &case_courante[1]);
                
                if (debug) {
                    printf("Dépile: (%d, %d)\n", case_courante[0], case_courante[1]);
                }
                
                pile_haut_pile(pile_solution, &case_courante[0], &case_courante[1]);
            }

            // Empiler la nouvelle position
            pile_empiler(pile_solution, nouvelle_position[0], nouvelle_position[1]);

            if (debug) {
                printf("Nouvelle position empilée: (%d, %d)\n", 
                       nouvelle_position[0], nouvelle_position[1]);
            }

        } else {
            // Plus de déplacements possibles ET plus d'alternatives
            peut_deplacer = 0;
            
            if (debug) {
                printf("Aucune solution trouvée - impasse complète\n");
            }
        }
    }

    if (solution_trouvee) {
        if (debug) {
            printf("\n✅ SOLUTION TROUVÉE!\n");
        }
        return 1;
    } else {
        if (debug) {
            printf("\n❌ AUCUNE SOLUTION\n");
        }
        return 0;
    }
}