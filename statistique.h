//
// Created by Phat on 02/11/2026.
//

#ifndef STATISTIQUE_H
#define STATISTIQUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#define TAILLE_PALMARES 5

typedef struct{
    char libelle[130];
    float valeur;
} Classement;

void calculerChiffreAffaires(Boutique *b, int mois, int annee, float *totalHT, float *totalTTC);

/* - Fonctions appelees depuis le menu statistiques de main.c - */
void afficherChiffreAffaires(Boutique *b);
void afficherChiffreAffairesPeriode(Boutique *b);
void afficherPalmaresProduits(Boutique *b);
void afficherPalmaresClients(Boutique *b);

#endif
