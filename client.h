#ifndef CLIENT_H
#define CLIENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"

/* - Fonctions appelees depuis le menu clients de main.c - */
void ajouterClient(Boutique *b);
void modifierClient(Boutique *b);
void supprimerClient(Boutique *b);
void afficherListeClients(Boutique *b);
void afficherUnClient(Boutique *b);

/* - Fonctions utilisables par les autres modules - */
int trouverIndiceClient(Boutique *b, int idClient);
int commandeEstAnnulee(Commande *commande);
float chiffreAffairesClient(Client *client);
int calculerPointsFidelite(float montantTTC);
void ajouterPointsFidelite(Client *client, int points);
void retirerPointsFidelite(Client *client, int points);
void afficherAdresse(Adresse *adresse);

#endif
