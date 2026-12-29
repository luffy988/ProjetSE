#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "passage.h"

#include "anneau.h"
#include "file.h"
#include "vehicule.h"

/* Un passage dans le rond-point : de la file jusqu'à une sortie.
   Renvoie la route par où la voiture est sortie. */
static int traverser(Vehicule *v)
{
    int secteur = secteur_entree(v->depart);
    int fin = secteur_sortie(v->arrivee);
    int sortie = v->arrivee; // la route par où elle sort vraiment

    file_attendre_tour(v->depart, v->numero); // 1. attendre d'être premier dans la file
    secteur_occuper(secteur, v);              // 2. entrer dans l'anneau (dort si c'est occupé)
    file_retirer(v->depart, v->renvois > 0);  // 3. quitter la file
    printf("v%d entre en S%d (%s -> %s)\n", v->numero, secteur,
           nom_route(v->depart), nom_route(v->arrivee));
    sleep(1);

    while (secteur != fin) { // 4. avancer jusqu'à la sortie
        if (secteur_avancer(secteur, v) == 1) {
            secteur = secteur_suivant(secteur);
            printf("v%d avance en S%d\n", v->numero, secteur);
            sleep(1);
        } else { // ordre du garde-fou : sortir ici
            sortie = route_de_sortie(secteur);
            fin = secteur; // la boucle va s'arrêter
            printf("v%d obéit : elle sort en S%d\n", v->numero, secteur);
        }
    }

    voiture_entrer(sortie);   // 5. attendre que le passage soit libre
    secteur_liberer(secteur); // 6. quitter l'anneau
    sleep(1);                 //    traverser le passage
    voiture_sortir(sortie);   // 7. rendre le passage
    return sortie;
}

void *vehicule(void *arg)
{
    Vehicule *v = arg; // la fiche de cette voiture
    int sortie = traverser(v);

    while (sortie != v->arrivee) { // mauvaise route : elle a été renvoyée
        printf("v%d fait demi-tour et reprend la file %s\n", v->numero, nom_route(sortie));
        v->renvois++;
        v->depart = sortie; // elle repart de là où elle est sortie
        file_revenir(sortie, v->numero);
        sortie = traverser(v);
    }

    printf("v%d sort : %s\n", v->numero, nom_route(sortie));
    free(v);
    return NULL;
}
