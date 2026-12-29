/*
 * config.h : tous les réglages du projet, au même endroit.
 * Pour changer le comportement de la simulation, on modifie seulement ce fichier.
 */
#ifndef CONFIG_H
#define CONFIG_H

/* Le carrefour */
#define NB_SECTEURS 8               /* secteurs de l'anneau : S0 à S7 */
#define NB_ROUTES 4                 /* Sud, Est, Nord, Ouest */
#define PLACES_PAR_FILE 3           /* places que le générateur peut remplir dans une file */

/* Les durées, en millisecondes */
#define SECTEUR_MIN_MS 800          /* temps passé dans un secteur */
#define SECTEUR_MAX_MS 1200
#define PIETON_TRAVERSE_MS 2000     /* traversée d'un piéton */
#define VOITURE_TRAVERSE_MS 500     /* traversée du passage piétons par une voiture */
#define VEHICULE_ARRIVEE_MIN_MS 800 /* temps entre deux véhicules */
#define VEHICULE_ARRIVEE_MAX_MS 1200
#define PIETON_ARRIVEE_MOY_MS 500   /* temps moyen entre deux piétons, les 4 passages réunis :
                                       1 toutes les 500 ms = 1 toutes les 2 s par passage */

/* Le garde-fou */
#define CONTROLE_MS 500             /* temps entre deux contrôles */
#define BLOCAGE_VISIBLE_MS 2000     /* temps où l'interblocage reste visible */
#define FAMINE_MS 5000              /* au-delà, une voiture qui attend à sa sortie est en famine */
#define REOUVERTURE_MAX 4           /* les entrées rouvrent s'il reste 4 véhicules ou moins */

/* L'affichage */
#define IMAGES_PAR_SECONDE 10
#define LARGEUR_MIN 100             /* taille minimale du terminal */
#define HAUTEUR_MIN 42

#endif
