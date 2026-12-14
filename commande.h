#ifndef COMMANDE_H
#define COMMANDE_H

#include <stdbool.h>
#include "types.h"

/* ---------- Calcul des montants ---------- */
int enCentimes(float montant);
int tauxDuCodePromo(char *code);
void calculCommande(Commande *c);

/* ---------- Recherche (NULL ou -1 si absent) ---------- */
Commande *trouverCommande(Boutique *b, int numero);
Commande *choisirCommande(Boutique *b);
int trouverLigne(Commande *c, char *reference);

/* ---------- Lignes, stock et points de fidelite ---------- */
bool ajouterLigneCommande(Commande *c, Produit *p, int quantite);
int saisirLigne(Boutique *b, int *quantite);
void ajusterStock(Boutique *b, char *reference, int variation);
void remettreStock(Boutique *b, Commande *c);
void recalculerPoints(Boutique *b, Commande *c, float ancienTTC);

/* ---------- Fonctionnalites du menu Commandes ---------- */
void creerCommande(Boutique *b);
void afficherDetailCommande(Boutique *b, Commande *c);
void afficherUneCommande(Boutique *b);
void ajouterLigne(Boutique *b);
void supprimerLigne(Boutique *b);
void changerStatut(Boutique *b);
void annulerCommande(Boutique *b);

/* ---------- Creativite : code promo et historique ---------- */
bool saisirCodePromo(char *dest);
void appliquerCodePromo(Boutique *b);
void enregistrerOperation(Boutique *b, int numeroCommande, char *action, float montantTTC);
void afficherHistorique(Boutique *b);

/* ---------- Donnees de demonstration (appelees par initialisation.c) ---------- */
int creerCommandeDemo(Boutique *b, CommandeDemo *modele);
int chargerCommandesDemo(Boutique *b);

#endif /* COMMANDE_H */
