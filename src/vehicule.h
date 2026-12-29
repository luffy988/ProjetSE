#ifndef VEHICULE_H
#define VEHICULE_H

/* la fiche d'une voiture */
typedef struct {
    int numero;
    int depart;  // route d'arrivée au rond-point
    int arrivee; // route où elle veut sortir
} Vehicule;

void *vehicule(void *arg); // la fonction du thread voiture

#endif
