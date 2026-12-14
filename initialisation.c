#include <stdio.h>
#include <stdlib.h>
#include "initialisation.h"
#include "commande.h"
#include <string.h>

/* Crée avec malloc le catalogue (8 produits), les clients (5) et l'historique, règle les compteurs,
puis charge les 6 commandes de démo. Renvoie 1 si tout a marché, 0 si un malloc a échoué. */
int initialiserDonneesTest(Boutique *b)
{
    b->produits = (Produit*) malloc(10 * sizeof(Produit));
    if (b->produits == NULL)
    {
        return 0;
    }
    b->nbProduits = 0;
    b->capaciteProduits = 10;

    Produit modele[] = {
        {"PRD-0001", "Clavier mecanique",  "Informatique",  79.90,  42, 10, 1},
        {"PRD-0002", "Souris sans fil",    "Informatique",  24.50,   8, 15, 1},
        {"PRD-0003", "Ecran 27 pouces",    "Informatique", 199.00,   6,  5, 1},
        {"PRD-0004", "Casque audio",       "Audio",         89.90,  25, 10, 1},
        {"PRD-0005", "Enceinte Bluetooth", "Audio",         59.90,  12,  8, 1},
        {"PRD-0006", "Cable HDMI 2 m",     "Accessoires",    9.90, 120, 30, 1},
        {"PRD-0007", "Hub USB-C 7 ports",  "Accessoires",   49.90,   4, 10, 1},
        {"PRD-0008", "Disque SSD 1 To",    "Stockage",     109.00,  18,  6, 1}
    };
    for (int i = 0; i < 8; i++)
    {
        b->produits[b->nbProduits] = modele[i];
        b->nbProduits++;
    }
    printf("%d produits charges\n", b->nbProduits);
    b->clients = (Client*) malloc(8 * sizeof(Client));
    if (b->clients == NULL)
    {
        /* Le malloc des clients a raté : on libère les produits déjà réservés,
   sinon fuite mémoire (le main s'arrête sans appeler detruireBoutique). */
        free(b->produits);
        return 0;
    }
    b->nbClients = 0;
    b->capaciteClients = 8;

    Client modeleClients[] = {
        {1, "Bernard", "Julie", "j.bernard@mail.fr", "0612345678",
            {"12 rue de la Paix", "Paris", "75002", "France"}, 0, 0, 0, NULL, 1},
        {2, "Do", "Phat", "dophat@mail.com", "0614345698",
                   {"3 boulevard Harry Kane", "Nice", "06002", "France"}, 0, 0, 0, NULL, 1},
        {3, "Mobutu", "Kilyan", "mobutukilyan@mail.com", "0718349658",
                        {"6 rue guillaumot", "Paris", "75012", "France"}, 0, 0, 0, NULL, 1},
        {4, "LEE", "Guillome", "leegui@mail.com", "0714222698",
                   {"10 rue des emeutes", "Saint-Denis", "93200", "France"}, 0, 0, 0, NULL, 1},
        {5, "Laurent", "Adrien", "pupuce@mail.com", "0694242998",
                         {"4 rue anne jena", "Paris", "75016", "France"}, 0, 0, 0, NULL, 1}

    };
    for (int i = 0; i < 5; i++)
    {
        b->clients[b->nbClients] = modeleClients[i];
        b->nbClients++;
    }
    printf("%d clients charges\n", b->nbClients);
    strcpy (b->nom, "ShopFlow");
    b->historique = (Operation*) malloc(10 * sizeof(Operation));
    if (b->historique == NULL)
    {
        free(b->clients);
        free(b->produits);
        return 0;
    }
    b->nbOperations = 0;
    b->capaciteOperations = 10;
    /* Compteurs : la boutique attribue elle-même les numéros (jamais de doublon).
   Prochaine commande : 1001 (comme dans le sujet). Prochain client : 6 (on a déjà les id de 1 à 5). */
    b->numeroSuivant = 1001;
    b->idClientSuivant = 6;
    if (chargerCommandesDemo(b) == 0)
    {
        detruireBoutique(b);
        return 0;
    }
    return 1;
}

/* Libère toute la mémoire réservée avec malloc :
les lignes de chaque commande, puis les commandes de chaque client, puis les clients, les produits et l'historique.
Cet ordre évite les fuites : libérer un client d'abord ferait perdre l'adresse de ses commandes. */
void detruireBoutique(Boutique *b)
{
    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            free(b->clients[i].commandes[j].lignes);
        }
        free(b->clients[i].commandes);
    }
        free(b->clients);
        free(b->produits);
        free(b->historique);
}

