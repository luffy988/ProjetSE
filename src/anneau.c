#include<pthread.h>
#include "anneau.h"
static int occupant[NB_SECTEURS];
static int attendu[NB_SECTEURS]; // 1 si la voiture de derriere attend ce secteur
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
        attendu[s]=0;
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

void secteur_avancer(int secteur, int numero){
    int suivant =secteur_suivant(secteur);
    pthread_mutex_lock(&mutex[suivant]); // prendre la cle du secteur de devant
    attendu[suivant]=1; // je dis que j'attends
    while(occupant[suivant] !=0){
        pthread_cond_wait(&libre[suivant],&mutex[suivant]);
    }
    attendu[suivant]=0; //je n'attends plus.
    occupant[suivant]=numero;
    pthread_mutex_unlock(&mutex[suivant]);
    secteur_liberer(secteur); // lache l'ancier secteur.
}


int anneau_bloque(void){
    int bloque=1;
    for(int s=0;s<NB_SECTEURS;s++){ // prendre les 8cles

        pthread_mutex_lock(&mutex[s]);
    }
    for(int s=0;s<NB_SECTEURS;s++){ // regarder 
        if(occupant[s]==0 || attendu[s]==0){
            bloque=0;
        }
    }
    for(int s=0;s<NB_SECTEURS;s++){ // rendre les 8 cles
        pthread_mutex_unlock(&mutex[s]);
    }
    return bloque;
}
