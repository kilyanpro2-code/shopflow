#ifndef CLIENT_H
#define CLIENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "types.h"      /* Client, Commande, Boutique */

/* ---------- Constantes ---------- */
#define CAPACITE_INITIALE_CLIENTS    4    /* si le repertoire n'est pas encore alloue */
#define CAPACITE_INITIALE_COMMANDES  2    /* premiere allocation de l'historique      */
#define FACTEUR_CROISSANCE           2    /* la capacite est multipliee par 2         */
#define ID_MAX                  999999    /* borne haute d'un identifiant saisi       */
#define LARGEUR_NOM_LISTE           24    /* largeur de la colonne "Client" (multiple de 8) */

/* Tailles des champs texte de Client (valeurs du sujet). Elles doivent
 * correspondre aux tailles des tableaux declares dans types.h :
 * char nom[50]; char prenom[50]; char email[80];                            */
#define TAILLE_NOM      50
#define TAILLE_PRENOM   50
#define TAILLE_EMAIL    80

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
