#include <stdio.h>

#include "anneau.h"
#include "etat.h"
#include "garde_fou.h"

void *garde_fou(void *arg){ // toutes les demi-secondes 
    (void)arg;

    while(dormir_ms(500)){
        if(anneau_bloque()){
            printf("INTERBLOCAGE: les 8 voitures s'arretent\n");
            dormir_ms(2000);
        }
    }
    return NULL;
}
