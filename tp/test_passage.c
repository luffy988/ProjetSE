/*
 * Test de l'étape 5 : un piéton arrive chaque seconde au passage Nord,
 * et une voiture veut passer. À observer : quand passe-t-elle ?
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "passage.h"
#include "pieton.h"

#define NB_PIETONS 8
#define NORD 2

void *voiture(void *arg)
{
    (void)arg;
    sleep(1);
    printf("voiture : je veux passer\n");
    voiture_entrer(NORD);
    printf("voiture : je passe\n");
    sleep(1);
    voiture_sortir(NORD);
    printf("voiture : c'est fait\n");
    return NULL;
}

int main(void)
{
    pthread_t v;
    pthread_t pietons[NB_PIETONS];

    passage_init();
    pthread_create(&v, NULL, voiture, NULL);
    for (int i = 0; i < NB_PIETONS; i++) {
        Pieton *p = malloc(sizeof(Pieton));
        p->numero = i + 1;
        p->route = NORD;
        pthread_create(&pietons[i], NULL, pieton, p);
        sleep(1);
    }

    pthread_join(v, NULL);
    for (int i = 0; i < NB_PIETONS; i++) {
        pthread_join(pietons[i], NULL);
    }
    printf("Fini\n");
    return 0;
}
