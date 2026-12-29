#ifndef FILE_H
#define FILE_H

void file_init(void);
int file_nombre(int route);
int file_ajouter(int numero);
int file_retirer(int route,int renvoyee);
void file_revenir(int route ,int numero);
int file_renvoyees(int route);
void file_attendre_tour(int route, int numero); // attend d'être le premier de la file

#endif
