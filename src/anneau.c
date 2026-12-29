#include<pthread.h>
#include "anneau.h"
static int occupant[NB_SECTEURS];
static pthread_mutex_t mutex[NB_SECTEURS]; // cle de chaque secteur 
static pthread_cond_t libre[NB_SECTEURS]; // la sonnette de chaque secteur
int secteur_entree(int route){
    int entrees[NB_ROUTES]={0,2,4,6};
    return entrees[route];
}
int secteur_sortie(int route){
    int sorties[NB_ROUTES]={7,1,3,5};
    return sorties[route];
}
int secteur_suivant(int secteur){
    return (secteur+1)%NB_SECTEURS;
}
const char *nom_route(int route){
    const char *noms[NB_ROUTES]={"Sud","Est","Nord","Ouest"};
    return noms[route];
}

void anneau_init(void){
    for(int s=0;s< NB_SECTEURS;s++){
        occupant[s]=0;
        pthread_mutex_init(&mutex[s],NULL);
        pthread_cond_init(&libre[s],NULL);
    }
}

void secteur_occuper(int secteur, int numero){
    pthread_mutex_lock(&mutex[secteur]);
    while(occupant[secteur]!=0){ // occupé ? on dort
        pthread_cond_wait(&libre[secteur],&mutex[secteur]);
    }
    occupant[secteur]=numero; // libre : on le prend
    pthread_mutex_unlock(&mutex[secteur]);
}

void secteur_liberer(int secteur){
    pthread_mutex_lock(&mutex[secteur]);
    occupant[secteur]=0;
    pthread_cond_broadcast(&libre[secteur]); // on sonne
    pthread_mutex_unlock(&mutex[secteur]);
}
