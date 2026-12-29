/*
 * Test de l'étape 4 : des voitures tournent dans l'anneau.
 * - 6 voitures, PAUSE 1  : tout le monde sort.
 * - 20 voitures, PAUSE 0 : interblocage, plus rien ne bouge (Ctrl+C pour arrêter).
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "anneau.h"
#include "file.h"
#include "passage.h"
#include "vehicule.h"

#define NB_VEHICULES 6
#define PAUSE 1 // secondes entre deux voitures

int main(void)
{
    pthread_t threads[NB_VEHICULES];

    file_init();
    anneau_init();
    passage_init();

    for (int i = 0; i < NB_VEHICULES; i++) {
        Vehicule *v = malloc(sizeof(Vehicule)); // une fiche par voiture
        v->numero = i + 1;
        v->depart = file_ajouter(v->numero);
        v->arrivee = rand() % NB_ROUTES;
        v->renvois = 0;
        pthread_create(&threads[i], NULL, vehicule, v);
        sleep(PAUSE);
    }

    for (int i = 0; i < NB_VEHICULES; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Fini\n");
    return 0;
}
