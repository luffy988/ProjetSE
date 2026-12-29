#ifndef PASSAGE_H
#define PASSAGE_H
void passage_init(void);
void pieton_entrer(int route);
void pieton_sortir(int route);
void voiture_entrer(int route);
void voiture_sortir(int route);

/* pour le garde-fou */
void passage_fermer(int route); // plus de nouveau pieton
int passage_famine(int route);  // 1 = une voiture attend depuis trop longtemps, on ferme

#endif
