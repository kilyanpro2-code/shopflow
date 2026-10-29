//
// Created by kilya on 29/10/2026.
//

#ifndef SHOPFLOW_TYPES_H
#define SHOPFLOW_TYPES_H
typedef struct
{
    int jour;
    int mois;
    int annee;
} Date;

typedef struct
{
    char rue[80];
    char ville[50];
    char codePostal[6];
    char pays[50];
} Adresse;
typedef struct
{
    char  reference[12];      /* PRD-0001 */
    char  designation[60];    /* Clavier mecanique */
    char  categorie[30];      /* Informatique */
    float prixUnitaireHT;     /* 79.90 : float car nombre a virgule */
    int   quantiteStock;      /* 42 */
    int   seuilAlerte;        /* 10 */
    int   actif;              /* 1 = en vente, 0 = supprime */
} Produit;
typedef struct
{
    char refProduit[12];
    char designation[60];
    int quantite;
    float prixUnitaireHT;
    float sousTotalHT;
} LigneCommande;
typedef struct
{
    int numero;
    int idClient;
    Date dateCommande;
    char statut[20];
    int nbLignes;
    int capaciteLignes;
    LigneCommande *lignes; // tableau dynamique (malloc)
    float montantBrutHT;
    float tauxRemise;
    float montantRemise;
    float montantHT;
    float montantTVA;
    float montantTTC;
    float fraisPort;
    Adresse adresseLivraison;
} Commande;
typedef struct
{
    int idClient;
    char nom[50];
    char prenom[50];
    char email[80];
    char telephone[15];
    Adresse adresse;
    int pointsFidelite;
    int nbCommandes;
    int capaciteCommandes;
    Commande *commandes; // tableau dynamique (malloc)
    int actif;
} Client;
typedef struct
{
    char nom[50];
    Produit *produits;   // tableau dynamique (malloc)
    int nbProduits;
    int capaciteProduits;
    Client *clients;   // tableau dynamique (malloc)
    int nbClients;
    int capaciteClients;
    int numeroSuivant;
    int idClientSuivant;
} Boutique;

#endif //SHOPFLOW_TYPES_H
