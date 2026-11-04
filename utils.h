//
// Created by Phat on 31/10/2026.
//

/*-Saisie et verification des donnees-*/

#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <string.h>

/* - Affichage - */
void afficherTitre(char titre[]);
void afficherErreur(char message[]);
void afficherSucces(char message[]);

/* - Saisie - */
void lireLigne(char ligne[], int taille);
int lireEntier(char message[]);
int lireEntierBorne(char message[], int min, int max);
void lireTexte(char message[], char destination[], int tailleMax);
void lireEmail(char message[], char destination[], int tailleMax);
void lireChiffres(char message[], char destination[], int tailleMax, int nombre);

/* - Saisie (utilisee par produit.c) - */
int saisirEntier(char message[], int min, int max);
float saisirReel(char message[], float min, float max);
void saisirChaine(char destination[], int taille, char message[]);

/* - Verification - */
int contientQueDesChiffres(char texte[]);
int validerEmail(char email[]);
int validerChiffres(char texte[], int nombre);
int contientMotCle(char texte[], char motCle[]);

#endif
