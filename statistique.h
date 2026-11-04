//
// Created by Phat on 02/11/2026.
//

#ifndef STATISTIQUE_H
#define STATISTIQUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "types.h"

/* ---------- Constantes ---------- */
#define TAILLE_PODIUM   5
#define TOUS_MOIS       0
#define TOUTES_ANNEES   0

/* ---------- Tri ---------- */

void trierRangsDecroissant(int *rang, float *valeurs, int n);

/* ---------- Chiffre d'affaires (commandes annulees exclues) ---------- */
void calculerChiffreAffaires(Boutique *b, int mois, int annee, float *ht, float *ttc);
void afficherChiffreAffaires(Boutique *b);
void afficherChiffreAffairesPeriode(Boutique *b);

/* ---------- Palmares ---------- */
int indexProduitParReference(Boutique *b, char *reference);
void afficherPalmaresProduits(Boutique *b);
void afficherPalmaresClients(Boutique *b);

#endif /* STATISTIQUE_H */
