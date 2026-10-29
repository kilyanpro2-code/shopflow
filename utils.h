//
// Created by Phat on 29/10/2026.
//

#ifndef SHOPFLOW_UTILS_H
#define SHOPFLOW_UTILS_H

#include <stddef.h>

#define LARGEUR_LIGNE 80
#define TAILLE_TAMPON 256

/*void viderBuffer (void)*/

int lireLigne(char *dest, size_t taille);

void lireChaine(const char *invite, char *dest, size_t taille);


int lireEntier(const char *invite, int min, int max);

float lireFloat(const char *invite, float min, float max);


int lireOuiNon(const char *invite);


void pause(void);

/* Validation des données */
int estChaineNonVide(const char *s);

int estNombreChiffres(const char *s, size_t n);

int validerCodePostal(const char *cp);

int validerTelephone(const char *tel);

int validerEmail(const char *email);

int estBissextile(int annee);

int joursDansMois(int mois, int annee);

int validerDate(int jour, int mois, int annee);

void supprimerEspaces(char *s);

void enMajuscules(char *s);


/* Affichage formate */

void afficherSeparateur(char c);

void afficherTitre(const char *titre);

void afficherMontant(float montant);

void afficherDate(int jour, int mois, int annee);

void afficherErreur(const char *message);
void afficherSucces(const char *message);
void afficherInfo(const char *message);
#endif //SHOPFLOW_UTILS_H
