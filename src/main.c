/*
 * main.c : lancement et arrêt du programme.
 *
 * Étape 1 : deux threads seulement, les deux générateurs.
 * Pour l'instant, ils écrivent un message au lieu de créer de vrais véhicules et piétons.
 */
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "config.h"
#include "etat.h"
#include "anneau.h"

void afficher_trajet(int depart , int arrivee){
    int secteur=secteur_entree(depart);
    int fin=secteur_sortie(arrivee);
    int nombre=1;
    printf("%s ->%s :s%d",nom_route(depart),nom_route(arrivee),secteur);
    while(secteur !=fin){
        secteur=secteur_suivant(secteur);
        printf(" s%d",secteur);
        nombre++;
    }
    printf("(%d secteurs)\n",nombre);
}

#define DUREE_ESSAI_S 5 /* étape 1 : le programme s'arrête tout seul après 5 s */

static void *generateur_vehicules(void *arg)
{
    (void)arg;
    unsigned int graine = 1;
    int numero = 0;

    while (dormir_ms(hasard(&graine, VEHICULE_ARRIVEE_MIN_MS, VEHICULE_ARRIVEE_MAX_MS))) {
        numero++;
        printf("[%4ld ms] véhicule %d créé\n", etat_temps_ms(), numero);
    }
    return NULL;
}

static void *generateur_pietons(void *arg)
{
    (void)arg;
    unsigned int graine = 2;
    int numero = 0;

    while (dormir_ms(hasard(&graine, 0, 2 * PIETON_ARRIVEE_MOY_MS))) {
        numero++;
        printf("[%4ld ms] piéton %d créé\n", etat_temps_ms(), numero);
    }
    return NULL;
}


/* Crée un thread, ou arrête le programme avec un message si ce n'est pas possible. */
static void lancer(pthread_t *thread, void *(*fonction)(void *))
{
    if (pthread_create(thread, NULL, fonction, NULL) != 0) {
        fprintf(stderr, "Erreur : impossible de créer un thread\n");
        exit(EXIT_FAILURE);
    }
}

int main(void)
{

    for(int depart= 0; depart<NB_ROUTES;depart++){
    for(int arrivee=0; arrivee<NB_ROUTES;arrivee++){
        afficher_trajet(depart,arrivee);
    }
}
    /*
     * On bloque Ctrl+C (SIGINT) avant de créer les threads, qui héritent de ce réglage.
     * Seul le programme principal le reçoit, avec sigtimedwait().
     */
    sigset_t signaux;
    sigemptyset(&signaux);
    sigaddset(&signaux, SIGINT);
    pthread_sigmask(SIG_BLOCK, &signaux, NULL);

    etat_init();
    printf("Démarrage : %d secteurs, %d routes (Ctrl+C pour arrêter)\n", NB_SECTEURS, NB_ROUTES);

    pthread_t vehicules, pietons;
    lancer(&vehicules, generateur_vehicules);
    lancer(&pietons, generateur_pietons);

    /* On attend Ctrl+C, ou la fin de l'essai. */
    struct timespec duree = {.tv_sec = DUREE_ESSAI_S, .tv_nsec = 0};
    if (sigtimedwait(&signaux, NULL, &duree) == SIGINT) {
        printf("\nCtrl+C reçu\n");
    }

    /* Arrêt propre : on prévient les threads, puis on attend qu'ils aient tous fini. */
    etat_demander_arret();
    pthread_join(vehicules, NULL);
    pthread_join(pietons, NULL);
    etat_detruire();

    printf("Tous les threads sont terminés\n");
    return EXIT_SUCCESS;
}
