#ifndef ANNEAU_H
#define ANNEAU_H

#define NB_SECTEURS 8               /* secteurs de l'anneau : S0 à S7 */
#define NB_ROUTES 4                 /* Sud, Est, Nord, Ouest */

#include "vehicule.h"

int secteur_sortie(int route);
int secteur_entree(int route);
int secteur_suivant(int secteur);
const char *nom_route(int route);
void anneau_init(void);
void secteur_occuper(int secteur, Vehicule *v);
void secteur_liberer(int secteur);
int secteur_avancer(int secteur, Vehicule *v); // 1 = avance, 0 = ordre de sortir
int anneau_bloque(void);
int anneau_nombre(void);
int route_de_sortie(int secteur);
void entrees_fermer(int valeur);
void secteur_ordonner_sortie(int secteur);
Vehicule secteur_voiture(int secteur); // une copie de la fiche 
#endif
