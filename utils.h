//
// Created by kilya on 31/10/2026.
//

#ifndef SHOPFLOW_UTILS_H
#define SHOPFLOW_UTILS_H
#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include "types.h"      /* Date et Adresse sont definis dans types.h */

/* ---------- Constantes ---------- */
#define TAILLE_BUFFER        256   /* taille du tampon de lecture d'une ligne */
#define LARGEUR_LIGNE         60   /* largeur des separateurs d'affichage     */
#define ANNEE_MIN           2000   /* bornes d'annee imposees par le sujet    */
#define ANNEE_MAX           2100
#define LONGUEUR_TELEPHONE    10   /* 10 chiffres                             */
#define LONGUEUR_CODE_POSTAL   5   /* 5 chiffres                              */

/* Tailles des champs texte de Adresse (valeurs du sujet). Elles doivent
 * correspondre aux tableaux declares dans types.h :
 * char rue[80]; char ville[50]; char pays[50];                              */
#define TAILLE_RUE      80
#define TAILLE_VILLE    50
#define TAILLE_PAYS     50

/* ---------- Saisie securisee ---------- */
/* Lit une ligne complete (sans le '\n'). Tampon vide si la lecture echoue. */
void lireLigne(char *buffer, int taille);

/* Redemande tant que la chaine est vide ou depasse tailleMax - 1 caracteres. */
void saisirChaine(char *dest, int tailleMax, char *message);

/* Redemande tant que la saisie n'est pas un entier compris entre min et max. */
int saisirEntier(char *message, int min, int max);

/* Redemande tant que la saisie n'est pas un reel positif entre min et max.   */
float saisirReel(char *message, float min, float max);

/* Pose une question o/n : retourne true pour 'o', false pour 'n'. */
bool saisirOuiNon(char *message);

/* Attend que l'utilisateur appuie sur Entree. */
void attendreEntree();

/* ---------- Validation ---------- */
bool estBissextile(int annee);
int  nbJoursDansMois(int mois, int annee);
bool validerDate(int jour, int mois, int annee);
bool estNumerique(char *chaine, int longueurAttendue);
bool validerEmail(char *email);

/* Saisies validees des champs structures (Date, email, telephone, adresse). */
void saisirDate(Date *d, char *message);
void saisirEmail(char *dest, int tailleMax);
void saisirTelephone(char *dest);
void saisirCodePostal(char *dest);
void saisirAdresse(Adresse *a);

/* ---------- Outils de recherche ---------- */
char enMinuscule(char c);
bool contientMotCle(char *texte, char *motCle);

/* ---------- Affichage formate ---------- */
void afficherSeparateur(char symbole);
void afficherEspaces(int nb);          /* affiche nb espaces (rien si nb <= 0) */
void afficherTitre(char *titre);
void afficherDate(Date *d);
void afficherAdresse(Adresse *a);
void afficherMontant(float montant);
void afficherErreur(char *message);
void afficherSucces(char *message);

#endif /* UTILS_H */
#endif //SHOPFLOW_UTILS_H
