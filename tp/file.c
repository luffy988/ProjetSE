#include<pthread.h>
#include<stdio.h>
#include<unistd.h>
#include"anneau.h"
#include"file.h"

#define NB_VEHICULES 16

void *producteur(void *arg){
    (void)arg;
for(int i=1;i<=NB_VEHICULES;i++){
    int route = file_ajouter(i);
    printf("+vehicule %d arrive : file %s\n",i,nom_route(route));

}

    return NULL;
}

void *consommateur(void *arg){
    (void)arg;
    int sorti =0;
    int route =0;
    sleep(2);
    while(sorti<NB_VEHICULES){
        int numero=file_retirer(route,0);
        if(numero!=0){
            printf("  -vehicule %d quitte la file %s\n", numero, nom_route(route));
            sorti++;
            sleep(1);
        }
        route=(route+1)%NB_ROUTES;
    }
    return NULL;
}

int main(void){
    
    pthread_t p,c;
    file_init();
    pthread_create(&p,NULL,producteur,NULL);
    pthread_create(&c,NULL,consommateur,NULL);
    pthread_join(p,NULL);
    pthread_join(c,NULL);
    return 0;
    
}
