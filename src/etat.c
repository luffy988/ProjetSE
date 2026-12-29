#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

#include "etat.h"

/* Ces variables sont partagées par tous les threads : le mutex les protège. */
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t reveil;
static bool arret = false;

static struct timespec debut; /* écrite une seule fois, avant de créer les threads */

void etat_init(void)
{
    /* On utilise l'horloge monotone : elle ne change pas si on règle l'heure du PC. */
    pthread_condattr_t attr;
    pthread_condattr_init(&attr);
    pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
    pthread_cond_init(&reveil, &attr);
    pthread_condattr_destroy(&attr);

    clock_gettime(CLOCK_MONOTONIC, &debut);
}

void etat_detruire(void)
{
    pthread_cond_destroy(&reveil);
    pthread_mutex_destroy(&mutex);
}

void etat_demander_arret(void)
{
    pthread_mutex_lock(&mutex);
    arret = true;
    pthread_cond_broadcast(&reveil); /* réveille tout le monde */
    pthread_mutex_unlock(&mutex);
}

bool etat_arret_demande(void)
{
    pthread_mutex_lock(&mutex);
    bool resultat = arret;
    pthread_mutex_unlock(&mutex);
    return resultat;
}

long etat_temps_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (t.tv_sec - debut.tv_sec) * 1000L + (t.tv_nsec - debut.tv_nsec) / 1000000L;
}

bool dormir_ms(long ms)
{
    /* Heure à laquelle il faut se réveiller */
    struct timespec fin;
    clock_gettime(CLOCK_MONOTONIC, &fin);
    fin.tv_sec += ms / 1000;
    fin.tv_nsec += (ms % 1000) * 1000000L;
    if (fin.tv_nsec >= 1000000000L) {
        fin.tv_sec++;
        fin.tv_nsec -= 1000000000L;
    }

    /*
     * On dort sur la variable de condition au lieu d'utiliser sleep().
     * Comme ça, une demande d'arrêt réveille le thread tout de suite.
     * Le while est obligatoire : un thread peut se réveiller sans raison.
     */
    pthread_mutex_lock(&mutex);
    int retour = 0;
    while (!arret && retour != ETIMEDOUT) {
        retour = pthread_cond_timedwait(&reveil, &mutex, &fin);
    }
    bool continuer = !arret;
    pthread_mutex_unlock(&mutex);
    return continuer;
}

int hasard(unsigned int *graine, int min, int max)
{
    return min + rand_r(graine) % (max - min + 1);
}
