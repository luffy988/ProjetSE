#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

#include "anneau.h"
#include "passage.h"
#include "pieton.h"

void *pieton(void *arg){
    Pieton *p=arg;

    pieton_entrer(p->route);
    printf("p%d traverse (%s)\n",p->numero,nom_route(p->route));
    sleep(2);
    pieton_sortir(p->route);
    printf(" p%d a fini\n",p->numero);
    free(p);
    return NULL;
}