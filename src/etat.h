/*
 * etat.h : l'état général du programme (temps écoulé et demande d'arrêt).
 * Tous les threads s'en servent pour dormir et pour savoir s'il faut s'arrêter.
 */
#ifndef ETAT_H
#define ETAT_H

#include <stdbool.h>

void etat_init(void);
void etat_detruire(void);

/* Demande l'arrêt et réveille tous les threads qui dorment dans dormir_ms(). */
void etat_demander_arret(void);
bool etat_arret_demande(void);

/* Temps écoulé depuis etat_init(), en millisecondes. */
long etat_temps_ms(void);

/* Dort pendant ms millisecondes. Renvoie false si l'arrêt a été demandé. */
bool dormir_ms(long ms);

/* Nombre au hasard entre min et max compris. Chaque thread a sa propre graine. */
int hasard(unsigned int *graine, int min, int max);

#endif
