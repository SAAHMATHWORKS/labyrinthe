// utilitaires.c
#include "utilitaires.h"
#include <stdlib.h>
#include <time.h>

int generer_aleatoire(int min, int max) {
    static int initialise = 0;
    if (!initialise) {
        srand(time(NULL));
        initialise = 1;
    }
    return min + rand() % (max - min + 1);
}
