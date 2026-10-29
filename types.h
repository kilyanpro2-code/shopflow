/*
 * types.h - Structures et constantes partagées par TOUS les modules
 * Comme vu en CM8, les nouveaux types sont définis dans un fichier .h.
 * Toutes les structures sont regroupées ici : Client contient un tableau de
 * Commande et le module commande a besoin du type Client. Si chaque 
   structure était dans son propre .h, client.h et commande.h devraient
 * s'inclure l'un l'autre (inclusion circulaire).
 */
#ifndef TYPES_H
#define TYPES_H

/*
 * Tailles des chaînes de caractères ('\0' compris)
 * Exemple : TAILLE_REFERENCE = 12 -> 11 caractères utiles + '\0'
 */
#define TAILLE_NOM_BOUTIQUE      50
#define TAILLE_REFERENCE         12
#define TAILLE_DESIGNATION       60
#define TAILLE_CATEGORIE         30
#define TAILLE_RUE               80
#define TAILLE_VILLE             50
#define TAILLE_CODE_POSTAL        6
#define TAILLE_PAYS              50
#define TAILLE_NOM               50
#define TAILLE_PRENOM            50
#define TAILLE_EMAIL             80
#define TAILLE_TELEPHONE         15
#define TAILLE_STATUT            20
#define TAILLE_TEXTE_OPERATION   80

/* Nombre de chiffres attendus */
#define NB_CHIFFRES_CODE_POSTAL   5
#define NB_CHIFFRES_TELEPHONE    10

/*
 * Statuts possibles d'une commande
 * Progression : EN_COURS -> EXPEDIEE -> LIVREE (sans retour)
 * Annulation  : uniquement depuis EN_COURS
 */
#define STATUT_EN_COURS  "EN_COURS"
#define STATUT_EXPEDIEE  "EXPEDIEE"
#define STATUT_LIVREE    "LIVREE"
#define STATUT_ANNULEE   "ANNULEE"

// Règles métier (section 2 du sujet) 
#define TAUX_TVA            20.0    /* en %, sur le montant HT après remise */
#define FRAIS_PORT           5.90   /* en euros, non soumis à la TVA         */
#define SEUIL_PORT_OFFERT   60.0    /* port offert si brut HT >= 60 EUR      */
#define EUROS_PAR_POINT     10      /* 1 point par tranche de 10 EUR TTC     */

// Paliers de remise, calculés sur le montant HT BRUT 
#define SEUIL_REMISE_5     100.0    /* de 100 a 299,99 EUR -> 5 %  */
#define SEUIL_REMISE_10    300.0    /* de 300 a 599,99 EUR -> 10 % */
#define SEUIL_REMISE_15    600.0    /* 600 EUR et plus     -> 15 % */

/* 
 * Capacités initiales des tableaux dynamiques.
 * Quand un tableau est plein, sa capacité est doublée avec realloc.*/
#define CAPACITE_INITIALE_PRODUITS    10
#define CAPACITE_INITIALE_CLIENTS      8
#define CAPACITE_INITIALE_COMMANDES    2
#define CAPACITE_INITIALE_LIGNES       2
#define CAPACITE_INITIALE_HISTORIQUE  16

// Premières valeurs des compteurs 
#define PREMIER_NUMERO_COMMANDE  1001
#define PREMIER_ID_CLIENT           1

// STRUCTURES (section 3 du sujet) //

//  Date  
typedef struct
{
    int jour;    /* 1 a 31, vérifié selon le mois */
    int mois;    /* 1 a 12 */
    int annee;   /* 2000 a 2100 */
} Date;

/* ---------- Adresse ---------- */
typedef struct
{
    char rue[TAILLE_RUE];
    char ville[TAILLE_VILLE];
    char codePostal[TAILLE_CODE_POSTAL];   // 5 chiffres S
    char pays[TAILLE_PAYS];
} Adresse;

// Produit 
typedef struct
{
    char  reference[TAILLE_REFERENCE];     // unique, ex : "PRD-0001"   
    char  designation[TAILLE_DESIGNATION];
    char  categorie[TAILLE_CATEGORIE];
    float prixUnitaireHT;                  // > 0                       
    int   quantiteStock;                   // >= 0                      
    int   seuilAlerte;                     // alerte si stock <= seuil  
    int   actif;                           // 1 = actif, 0 = supprimé   
} Produit;

/* ---------- LigneCommande ---------- */
typedef struct
{
    char  refProduit[TAILLE_REFERENCE];    /* référence au catalogue      */
    char  designation[TAILLE_DESIGNATION]; /* recopiée au moment de vente */
    int   quantite;                        /* >= 1                        */
    float prixUnitaireHT;                  /* recopié au moment de vente  */
    float sousTotalHT;                     /* quantite x prixUnitaireHT   */
} LigneCommande;

/* ---------- Commande (composition : contient une Date et une Adresse) ---- */
typedef struct
{
    int            numero;            /* attribué par la boutique   */
    int            idClient;          /* client propriétaire        */
    Date           dateCommande;
    char           statut[TAILLE_STATUT];
    int            nbLignes;          /* lignes saisies             */
    int            capaciteLignes;    /* taille du tableau alloué   */
    LigneCommande *lignes;            /* tableau DYNAMIQUE          */
    float          montantBrutHT;     /* somme des sous-totaux      */
    float          tauxRemise;        /* 0, 5, 10 ou 15             */
    float          montantRemise;
    float          montantHT;         /* brut - remise              */
    float          montantTVA;        /* 20 % du HT                 */
    float          montantTTC;        /* HT + TVA + port            */
    float          fraisPort;         /* 0 ou 5.90                  */
    Adresse        adresseLivraison;  /* copie de l'adresse client  */
} Commande;

/* ---------- Client ---------- */
typedef struct
{
    int       idClient;                  /* attribué par la boutique */
    char      nom[TAILLE_NOM];
    char      prenom[TAILLE_PRENOM];
    char      email[TAILLE_EMAIL];       /* contient '@', unique     */
    char      telephone[TAILLE_TELEPHONE];
    Adresse   adresse;
    int       pointsFidelite;
    int       nbCommandes;
    int       capaciteCommandes;
    Commande *commandes;                 /* tableau DYNAMIQUE        */
    int       actif;                     /* 1 = actif, 0 = supprimé  */
} Client;

/* ---------- Fonctionnalité créative n°2 : une ligne de l'historique ------ */
typedef struct
{
    int  numeroOperation;                  /* 1, 2, 3...                    */
    char texte[TAILLE_TEXTE_OPERATION];    /* ex : "Creation de la commande" */
    int  numero;                           /* commande ou client concerné,
                                              0 si aucun                    */
} Operation;

/* ---------- Boutique (structure racine, possédée par main.c) ---------- */
typedef struct
{
    char       nom[TAILLE_NOM_BOUTIQUE];
    Produit   *produits;          /* catalogue : tableau DYNAMIQUE     */
    int        nbProduits;
    int        capaciteProduits;
    Client    *clients;           /* répertoire : tableau DYNAMIQUE    */
    int        nbClients;
    int        capaciteClients;
    int        numeroSuivant;     /* prochain numéro de commande       */
    int        idClientSuivant;   /* prochain identifiant client       */
    Operation *historique;        /* journal : tableau DYNAMIQUE       */
    int        nbOperations;
    int        capaciteHistorique;
} Boutique;

#endif
