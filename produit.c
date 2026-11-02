#include <stdio.h>
#include "produit.h"
#include <string.h>
#include <stdlib.h>
#include "utils.h"

/* Affiche en alerte les produits actifs dont le stock est inférieur ou égal
à leur seuil d'alerte (référence, désignation, quantité et seuil). */
void afficherAlertesStock(Boutique *b)
{
    for (int i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1 && b->produits[i].quantiteStock <= b->produits[i].seuilAlerte)
        {
            printf("ALERTE %s - %s : stock %d (seuil %d)\n",
                   b->produits[i].reference,
                   b->produits[i].designation,
                   b->produits[i].quantiteStock,
                   b->produits[i].seuilAlerte);
        }
    }
}

/* Affiche les produits actifs du catalogue (référence, désignation, catégorie, prix HT,
stock et valeur = prix x stock), puis la valeur totale du stock. */
void afficherCatalogue(Boutique *b)
{
    float valeurTotale = 0;

    for (int i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1)
        {
            float valeur = b->produits[i].prixUnitaireHT * b->produits[i].quantiteStock;
            printf("%s - %s - %s - %.2f EUR - stock %d - valeur %.2f EUR\n",
                   b->produits[i].reference,
                   b->produits[i].designation,
                   b->produits[i].categorie,
                   b->produits[i].prixUnitaireHT,
                   b->produits[i].quantiteStock,
                   valeur);
            valeurTotale = valeurTotale + valeur;
        }
    }
    printf("Valeur totale du stock : %.2f EUR\n", valeurTotale);
}

/* Prend la référence reçue et cherche le produit qui a exactement cette référence.
Renvoie son numéro de case s'il existe, sinon -1. */
int trouverProduit(Boutique *b, char *reference)
{
    for (int i = 0; i < b->nbProduits; i++)
    {
        if (strcmp(b->produits[i].reference, reference) == 0)
        {
            return i;
        }
    }
    return -1;
}

/* Double la capacité du catalogue (appelée par ajouterProduit quand il est plein).
Renvoie 1 si ça a marché, 0 si realloc a échoué. */
int agrandirCatalogue(Boutique *b)
{
    int nouvelleCapacite = b->capaciteProduits * 2;
    // On passe par nouveau : si realloc échoue (NULL), b->produits garde l'ancien catalogue.
    Produit *nouveau = (Produit *) realloc(b->produits, nouvelleCapacite * sizeof(Produit));
    if (nouveau == NULL)
    {
        return 0;
    }
    b->produits = nouveau;
    b->capaciteProduits = nouvelleCapacite;
    return 1;
}

/* Ajoute un produit saisi au clavier (agrandit le catalogue s'il est plein).
Refuse si la référence existe déjà ou s'il n'y a plus assez de mémoire. */
void ajouterProduit(Boutique *b)
{
    if (b->nbProduits == b->capaciteProduits)
    {
        if (agrandirCatalogue(b) == 0)
        {
            afficherErreur("Memoire insuffisante, produit non ajoute");
            return;
        }
    }
    Produit p;

    saisirChaine(p.reference, 12, "Reference (ex : PRD-0009) : ");

    if (trouverProduit(b, p.reference) != -1)
    {
        afficherErreur("Cette reference existe deja");
        return;
    }
    saisirChaine(p.designation, 60, "Designation : ");
    saisirChaine(p.categorie, 30, "Categorie : ");
    p.prixUnitaireHT = saisirReel("Prix unitaire HT : ", 0.01, 100000);
    p.quantiteStock = saisirEntier("Quantite en stock : ", 0, 100000);
    p.seuilAlerte = saisirEntier("Seuil d'alerte : ", 0, 100000);
    p.actif = 1;
    b->produits[b->nbProduits] = p;
    b->nbProduits++;
    afficherSucces("Produit ajoute");
}

/* Modifie le prix HT, le stock et le seuil d'alerte d'un produit actif.
Affiche une erreur si la référence est introuvable ou si le produit est supprimé. */
void modifierProduit(Boutique *b)
{
    char reference[12];
    int indice;

    saisirChaine(reference, 12, "Reference du produit a modifier : ");
    indice = trouverProduit(b, reference);

    if (indice == -1)
    {
        afficherErreur("Produit introuvable");
        return;
    }

    if (b->produits[indice].actif == 0)
    {
        afficherErreur("Ce produit a ete supprime");
        return;
    }

    b->produits[indice].prixUnitaireHT = saisirReel("Nouveau prix unitaire HT : ", 0.01, 100000);
    b->produits[indice].quantiteStock = saisirEntier("Nouveau stock : ", 0, 100000);
    b->produits[indice].seuilAlerte = saisirEntier("Nouveau seuil d'alerte : ", 0, 100000);
    afficherSucces("Produit modifie");
}

/* Appelée par supprimerProduit : vérifie si le produit est dans une commande non annulée.
Renvoie 1 si oui, 0 sinon. */
int produitDansCommande(Boutique *b, char *reference)
{
    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            if (strcmp(b->clients[i].commandes[j].statut, "ANNULEE") != 0)
            {
                for (int k = 0; k < b->clients[i].commandes[j].nbLignes; k++)
                {
                    if (strcmp(b->clients[i].commandes[j].lignes[k].refProduit, reference) == 0)
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* Supprime un produit par sa référence (suppression logique : actif passe à 0).
Erreur si le produit est introuvable, déjà supprimé ou présent dans une commande non annulée. */
void supprimerProduit(Boutique *b)
{
    char reference[12];
    int indice;

    saisirChaine(reference, 12, "Reference du produit a supprimer : ");
    indice = trouverProduit(b, reference);

    if (indice == -1)
    {
        afficherErreur("Produit introuvable");
        return;
    }

    if (b->produits[indice].actif == 0)
    {
        afficherErreur("Ce produit est deja supprime");
        return;
    }

    if (produitDansCommande(b, reference) == 1)
    {
        afficherErreur("Produit present dans une commande non annulee");
        return;
    }

    b->produits[indice].actif = 0;
    afficherSucces("Produit supprime");
}

/* Cherche les produits actifs par référence exacte ou par mot-clé dans la désignation,
et les affiche. Affiche une erreur si aucun produit ne correspond. */
void rechercherProduit(Boutique *b)
{
    char texte[60];
    int nbTrouves = 0;

    saisirChaine(texte, 60, "Reference ou mot-cle : ");

    for (int i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1)
        {
            if (strcmp(b->produits[i].reference, texte) == 0 || contientMotCle(b->produits[i].designation, texte))
            {
                printf("%s - %s - %.2f EUR - stock %d\n",
                  b->produits[i].reference,
                  b->produits[i].designation,
                  b->produits[i].prixUnitaireHT,
                  b->produits[i].quantiteStock);
                nbTrouves++;
            }
        }
    }

    if (nbTrouves == 0)
    {
        afficherErreur("Aucun produit trouve");
    }
}
