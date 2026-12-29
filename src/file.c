#include<pthread.h>
#include<semaphore.h>
#include<stdlib.h>
#include"config.h"
#include"file.h"
#define TAILLE_FILE 50 // large : une renvoyée est toujours acceptée

typedef struct{
    int numeros[TAILLE_FILE];
    int nombre;
    int renvoyees; // les voitures renvoyees par le garde fou
    pthread_mutex_t mutex;
    pthread_cond_t tour; // la sonnette : "c'est ton tour"
}FileAttente;

static FileAttente files[NB_ROUTES];
static sem_t places_libres;

void file_init(void){
    for(int r=0;r<NB_ROUTES;r++){
        files[r].nombre=0;
        files[r].renvoyees=0;
        pthread_mutex_init(&files[r].mutex,NULL);
        pthread_cond_init(&files[r].tour,NULL);
    }
    sem_init(&places_libres,0,PLACES_PAR_FILE*NB_ROUTES);
}

int file_nombre(int route){
    pthread_mutex_lock(&files[route].mutex);
    int n=files[route].nombre-files[route].renvoyees;
    pthread_mutex_unlock(&files[route].mutex);
    return n;
}
/*on ajoute et retirer  un element a la file d'attente */
int file_ajouter(int numero){
    sem_wait (&places_libres); // attend une place
    int r=rand()%NB_ROUTES; // une route au hazard
    while(file_nombre(r)==PLACES_PAR_FILE){ //pleine?la suivante
        r=(r+1)%NB_ROUTES;
    }
    pthread_mutex_lock(&files[r].mutex);
    files[r].numeros[files[r].nombre]=numero; // en bout de file
    files[r].nombre++;
    pthread_mutex_unlock(&files[r].mutex);
    return r;
}

int file_retirer(int route,int renvoyee){
    int numero=0;
    pthread_mutex_lock(&files[route].mutex);
    if(files[route].nombre>0){
        numero=files[route].numeros[0]; 
        files[route].nombre--;
    for(int i=0;i<files[route].nombre;i++){
        files[route].numeros[i]=files[route].numeros[i+1];
    }
    }
    if(renvoyee==1){
        files[route].renvoyees--;
    }
    pthread_cond_broadcast(&files[route].tour); // la file a avancé
    pthread_mutex_unlock(&files[route].mutex);
    if(numero!=0 && renvoyee==0){ // une renvoyée n'avait pas pris de place
        sem_post(&places_libres); // libère une place
    }
    return numero;
}

void file_attendre_tour(int route, int numero){
    pthread_mutex_lock(&files[route].mutex);
    while(files[route].numeros[0]!=numero){ // pas encore premier ? on dort
        pthread_cond_wait(&files[route].tour,&files[route].mutex);
    }
    pthread_mutex_unlock(&files[route].mutex);
}

void file_revenir(int route, int numero){
    pthread_mutex_lock(&files[route].mutex);
     files[route].numeros[files[route].nombre]=numero; // en bout de file
    files[route].nombre++;
    files[route].renvoyees++;
    pthread_mutex_unlock(&files[route].mutex);
}


int file_renvoyees(int route){
    pthread_mutex_lock(&files[route].mutex);
    int n=files[route].renvoyees;
    pthread_mutex_unlock(&files[route].mutex);
    return n;
}
