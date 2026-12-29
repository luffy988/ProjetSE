#include <stdio.h>

#include "anneau.h"
#include "etat.h"
#include "file.h"
#include "garde_fou.h"
#include "passage.h"

/* choisit une voiture devant une sortie : le plus petit score gagne */
static int choisir(void){
    int choix=1;
    int meilleur=1000000;
    for(int s=1;s<NB_SECTEURS;s=s+2){ // S1, S3, S5, S7
        Vehicule v=secteur_voiture(s);
        int route=route_de_sortie(s);
        int chemin=(secteur_sortie(v.arrivee)-s+NB_SECTEURS)%NB_SECTEURS;
        int score=1000*file_renvoyees(route)+100*v.renvois+10*file_nombre(route)-chemin;
        if(score<meilleur){
            meilleur=score;
            choix=s;
        }
    }
    return choix;
}

void *garde_fou(void *arg){ // toutes les demi-secondes 
    (void)arg;
    int ferme=0; // 1 quand les entrées sont fermées

    while(dormir_ms(500)){
        if(anneau_bloque()){
            printf("INTERBLOCAGE: les 8 voitures s'arretent. Entrees fermees\n");
            entrees_fermer(1);
            ferme=1;
            dormir_ms(2000); // le temps de voir le blocage
            int s=choisir();
            printf("Garde-fou: v%d sort ici, en S%d\n",secteur_voiture(s).numero,s);
            passage_fermer(route_de_sortie(s)); // pour qu'elle sorte vite
            secteur_ordonner_sortie(s);
        }
        if(ferme==1 && anneau_nombre()<=4){
            entrees_fermer(0);
            ferme=0;
            printf("Entrees rouvertes\n");
        }
        for(int r=0;r<NB_ROUTES;r++){ // les 4 passages pietons
            if(passage_famine(r)==1){
                printf("FAMINE: passage %s ferme aux nouveaux pietons\n",nom_route(r));
            }
        }
    }
    return NULL;
}
