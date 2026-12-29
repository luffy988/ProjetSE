/*
 * main.c : lance le rond-point.
 * Deux threads tournent en boucle : un crée les voitures, l'autre les piétons.
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#include "anneau.h"
#include "etat.h"
#include "file.h"
#include "passage.h"
#include "pieton.h"
#include "vehicule.h"

void *generateur_vehicules(void *arg)
{
    (void)arg;
    int numero = 0;

    while (dormir_ms(1000)) { // une voiture par seconde
        pthread_t t;
        Vehicule *v = malloc(sizeof(Vehicule)); // la fiche de la voiture (rendue par free dans vehicule.c)
        numero++;
        v->numero = numero;
        v->depart = file_ajouter(numero); // attend si les files sont pleines
        v->arrivee = rand() % NB_ROUTES;
        pthread_create(&t, NULL, vehicule, v);
        pthread_detach(t); // on n'attendra pas ce thread
    }
    return NULL;
}

void *generateur_pietons(void *arg)
{
    (void)arg;
    int numero = 0;

    while (dormir_ms(500)) { // deux piétons par seconde
        pthread_t t;
        Pieton *p = malloc(sizeof(Pieton));
        numero++;
        p->numero = numero;
        p->route = rand() % NB_ROUTES;
        pthread_create(&t, NULL, pieton, p);
        pthread_detach(t);
    }
    return NULL;
}

int main(void)
{
    pthread_t g1, g2;

    etat_init();
    file_init();
    anneau_init();
    passage_init();

    pthread_create(&g1, NULL, generateur_vehicules, NULL);
    pthread_create(&g2, NULL, generateur_pietons, NULL);
    pthread_join(g1, NULL);
    pthread_join(g2, NULL);
    return 0;
}
