//
// Created by Phat on 29/10/2026.
//

#ifndef SHOPFLOW_UTILS_H
#define SHOPFLOW_UTILS_H

#include <stddef.h>

#define LARGEUR_LIGNE 80
#define TAILLE_TAMPON 256

/*
void viderBuffer (void);

/*lit juste une ligne dans dest*/
int lireLigne(char *dest, size_t taille);

/*affiche invite et apres il lit une chaine NON VIDE*/
void lireChaine(const char *invite, char *dest, size_t taille);

/*permet de prendre un chiffre entre min et max*/
int lireEntier(const char *invite, int min, int max);

float lireFloat(const char *invite, float min, float max);


int lireOuiNon(const char *invite);


void pause(void);

/* Validation des données */
int estChaineNonVide(const char *s);

int estNombreChiffres(const char *s, size_t n);

/* Code postal : 5 chiffres. */
int validerCodePostal(const char *cp);

/* Telephone : 10 chiffres. */
int validerTelephone(const char *tel);

/* Email : contient un seul '@', texte avant, un '.' apres le '@', pas d'espace. */
int validerEmail(const char *email);

/* 1 si l'annee est bissextile. */
int estBissextile(int annee);

/* Nombre de jours du mois (tient compte des annees bissextiles), 0 si mois invalide. */
int joursDansMois(int mois, int annee);

/* Date valide : 2000 <= annee <= 2100, 1 <= mois <= 12, jour coherent. */
int validerDate(int jour, int mois, int annee);
void supprimerEspaces(char *s);

/* Met la chaine en majuscules (modifie s). */
void enMajuscules(char *s);

/* 1 si motCle apparait dans texte, sans tenir compte de la casse
 * (utile pour la recherche par mot-cle de la designation). */
int contientMotCle(const char *texte, const char *motCle);

/* Affichage formate */

/* Affiche une ligne de separation. */
void afficherSeparateur(char c);

/* Affiche un titre encadre. */
void afficherTitre(const char *titre);

/* Affiche un montant en euros avec 2 decimales (ex : 79.90 EUR). */
void afficherMontant(float montant);

/* Affiche une date au format JJ/MM/AAAA. */
void afficherDate(int jour, int mois, int annee);

/* Affiche un message d'erreur / de succes / d'information. */
void afficherErreur(const char *message);
void afficherSucces(const char *message);
void afficherInfo(const char *message);
#endif //SHOPFLOW_UTILS_H
