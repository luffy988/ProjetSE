#include<pthread.h>
#include "anneau.h"
static Vehicule *occupant[NB_SECTEURS]; // la fiche de la voiture, 0 = libre
static int attendu[NB_SECTEURS]; // 1 si la voiture de derriere attend ce secteur
static int ordre[NB_SECTEURS];   // 1 si la voiture de derrière doit sortir
static int ferme[NB_SECTEURS];   // 1 si on ne peut plus entrer par ce secteur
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
        ordre[s]=0;
        ferme[s]=0;
        pthread_mutex_init(&mutex[s],NULL);
        pthread_cond_init(&libre[s],NULL);
    }
}

void secteur_occuper(int secteur, Vehicule *v){
    pthread_mutex_lock(&mutex[secteur]);
    while(occupant[secteur]!=0 || ferme[secteur]==1){ // occupé ? on dort
        pthread_cond_wait(&libre[secteur],&mutex[secteur]);
    }
    occupant[secteur]=v; // libre : on le prend
    pthread_mutex_unlock(&mutex[secteur]);
}

void secteur_liberer(int secteur){
    pthread_mutex_lock(&mutex[secteur]);
    occupant[secteur]=0;
    pthread_cond_broadcast(&libre[secteur]); // on sonne
    pthread_mutex_unlock(&mutex[secteur]);
}

int secteur_avancer(int secteur, Vehicule *v){
    int suivant=secteur_suivant(secteur);
    int avance=1;
    pthread_mutex_lock(&mutex[suivant]);
    attendu[suivant]=1;
    while(occupant[suivant]!=0 && ordre[suivant]==0){ // occupé et pas d'ordre : on dort
        pthread_cond_wait(&libre[suivant],&mutex[suivant]);
    }
    attendu[suivant]=0;
    if(ordre[suivant]==1){       // réveillée par le garde-fou
        ordre[suivant]=0;
        avance=0;
    }else{                       // réveillée parce que c'est libre
        occupant[suivant]=v;
    }
    pthread_mutex_unlock(&mutex[suivant]);
    if(avance==1){
        secteur_liberer(secteur);
    }
    return avance;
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

int anneau_nombre(void){ // combien de voitures dans l'anneau
    int n=0;
    for(int s=0;s<NB_SECTEURS;s++){
        pthread_mutex_lock(&mutex[s]);
        if(occupant[s]!=0){
            n++;
        }
        pthread_mutex_unlock(&mutex[s]);
    }
    return n;
}

int route_de_sortie(int secteur){ // S1 -> Est, S3 -> Nord, S5 -> Ouest, S7 -> Sud
    for(int r=0;r<NB_ROUTES;r++){
        if(secteur_sortie(r)==secteur){
            return r;
        }
    }
    return 0;
}

void entrees_fermer(int valeur){ // 1 = fermer, 0 = rouvrir
    for(int s=0;s<NB_SECTEURS;s++){
        pthread_mutex_lock(&mutex[s]);
        ferme[s]=valeur;
        pthread_cond_broadcast(&libre[s]);
        pthread_mutex_unlock(&mutex[s]);
    }
}

void secteur_ordonner_sortie(int secteur){
    int suivant=secteur_suivant(secteur); // la voiture dort sur cette sonnette
    pthread_mutex_lock(&mutex[suivant]);
    ordre[suivant]=1;
    pthread_cond_broadcast(&libre[suivant]);
    pthread_mutex_unlock(&mutex[suivant]);
}

Vehicule secteur_voiture(int secteur){
    Vehicule copie={0,0,0,0};
    pthread_mutex_lock(&mutex[secteur]);
    if(occupant[secteur]!=0){
        copie=*occupant[secteur];
    }
    pthread_mutex_unlock(&mutex[secteur]);
    return copie;
}
