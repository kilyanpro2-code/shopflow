#ifndef CLIENT_H
#define CLIENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "types.h"

/* ---------- Constantes ---------- */
#define CAPACITE_INITIALE_CLIENTS    4
#define CAPACITE_INITIALE_COMMANDES  2
#define FACTEUR_CROISSANCE           2
#define ID_MAX                  999999

/* ---------- Recherche (indice dans b->clients, ou -1 si absent) ---------- */
int trouverClientParId(Boutique *b, int idClient);
int trouverClientParEmail(Boutique *b, char *email);
int choisirClient(Boutique *b);

/* ---------- Gestion des clients ---------- */
bool insererClient(Boutique *b, Client *nouveau);
void ajouterClient(Boutique *b);
void modifierClient(Boutique *b);
void supprimerClient(Boutique *b);

/* ---------- Affichage ---------- */
void afficherFicheClient(Client *c);
void afficherListeClients(Boutique *b);
void afficherClient(Boutique *b);

/* ---------- Commandes et fidelite ---------- */
/* Copie *cmd dans l'historique de c : c devient proprietaire de cmd->lignes
* (ne pas la liberer ailleurs). Tout pointeur vers c->commandes[i] detenu
* avant l'appel peut devenir invalide (realloc).                           */
bool ajouterCommandeAuClient(Client *c, Commande *cmd);
int nbCommandesNonAnnulees(Client *c);
float chiffreAffairesClient(Client *c);          /* total HT hors annulees */
void ajouterPointsFidelite(Client *c, float montantTTC);
void retirerPointsFidelite(Client *c, float montantTTC);
void libererClient(Client *c);

#endif /* CLIENT_H */