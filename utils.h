//
// Created by Phat on 29/10/2026.
//

#ifndef SHOPFLOW_UTILS_H
#define SHOPFLOW_UTILS_H

#include <stddef.h>

#define LARGEUR_LIGNE 80
#define TAILLE_TAMPON 256

void viderBuffer (void);

/*lit juste une ligne dans dest*/
int lireLigne(char *dest, size_t taille)

/*affiche invite et apres il lit une chaine NON VIDE*/
void lireChaine(const char *invite, char *dest, size_t taille);


int lireEntier(const char *invite, int min, int max);

float lireFloat(const char *invite, float min, float max);


int lireOuiNon(const char *invite);


void pause(void);

int estChaineNonVide(const char *s);

#endif //SHOPFLOW_UTILS_H


