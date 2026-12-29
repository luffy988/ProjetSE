#include <stdio.h>

#include "anneau.h"
#include "etat.h"
#include "garde_fou.h"

void *garde_fou(void *arg){ // toutes les demi-secondes 
    (void)arg;
    int ferme=0; // 1 quand les entrées sont fermées

    while(dormir_ms(500)){
        if(anneau_bloque()){
            printf("INTERBLOCAGE: les 8 voitures s'arretent. Entrees fermees\n");
            entrees_fermer(1);
            ferme=1;
            dormir_ms(2000); // le temps de voir le blocage
            printf("Garde-fou: la voiture en S1 sort ici\n");
            secteur_ordonner_sortie(1);
        }
        if(ferme==1 && anneau_nombre()<=4){
            entrees_fermer(0);
            ferme=0;
            printf("Entrees rouvertes\n");
        }
    }
    return NULL;
}
