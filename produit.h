//
// Created by kilya on 30/10/2026.
//

#ifndef SHOPFLOW_PRODUIT_H
#define SHOPFLOW_PRODUIT_H
#include "types.h"
void afficherCatalogue(Boutique *b);
void afficherAlertesStock(Boutique *b);
int trouverProduit(Boutique *b, char *reference);
int agrandirCatalogue(Boutique *b);
void ajouterProduit(Boutique *b);
void modifierProduit(Boutique *b);
void supprimerProduit(Boutique *b);
void rechercherProduit(Boutique *b);
#endif //SHOPFLOW_PRODUIT_H
