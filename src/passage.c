#include <pthread.h>

#include "config.h"
#include "etat.h"
#include "passage.h"

typedef struct{
    int pietons;    // le nombre de pietons qui traversent.
    int voiture; // 1 si une voiture traverse, 0 sinon.
    int ferme;   // 1 si les nouveaux pietons doivent attendre
    long attente; // l'heure ou la voiture a commence a attendre, 0 = personne n'attend
    pthread_mutex_t mutex;
    pthread_cond_t change;// la sonette:indique le changement 
}Passage;
static Passage passages[NB_ROUTES];
void passage_init(void){
    for(int r=0; r < NB_ROUTES;r++){
        passages[r].pietons =0;
        passages[r].voiture=0;
        passages[r].ferme=0;
        passages[r].attente=0;
        pthread_mutex_init(&passages[r].mutex,NULL);
        pthread_cond_init(&passages[r].change,NULL);
    }
}

void pieton_entrer(int route){
    pthread_mutex_lock(&passages[route].mutex);
    while(passages[route].voiture==1 || passages[route].ferme==1){
        pthread_cond_wait(&passages[route].change,&passages[route].mutex);
    }
    passages[route].pietons++;
    pthread_mutex_unlock(&passages[route].mutex);
}

void pieton_sortir(int route){
    pthread_mutex_lock(&passages[route].mutex);
    passages[route].pietons--;
    pthread_cond_broadcast(&passages[route].change);
    pthread_mutex_unlock(&passages[route].mutex);
}
void voiture_entrer(int route){
    pthread_mutex_lock(&passages[route].mutex);
    passages[route].attente=etat_temps_ms(); // je note l'heure
    while(passages[route].pietons>0 ||passages[route].voiture==1){
        pthread_cond_wait(&passages[route].change,&passages[route].mutex);
    }
    passages[route].attente=0; // je n'attends plus
    passages[route].voiture=1;
    pthread_mutex_unlock(&passages[route].mutex);
}

void voiture_sortir(int route){
    pthread_mutex_lock(&passages[route].mutex);
    passages[route].voiture=0;
    passages[route].ferme=0; // la voiture est passee : on rouvre aux pietons
    pthread_cond_broadcast(&passages[route].change);
    pthread_mutex_unlock(&passages[route].mutex);
}

void passage_fermer(int route){
    pthread_mutex_lock(&passages[route].mutex);
    passages[route].ferme=1;
    pthread_mutex_unlock(&passages[route].mutex);
}

int passage_famine(int route){
    int famine=0;
    pthread_mutex_lock(&passages[route].mutex);
    if(passages[route].attente!=0 && passages[route].ferme==0
       && etat_temps_ms()-passages[route].attente>FAMINE_MS){
        famine=1;
        passages[route].ferme=1;
    }
    pthread_mutex_unlock(&passages[route].mutex);
    return famine;
}
