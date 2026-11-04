//
// Created by Phat on 31/10/2026.
//
/* - Chiffre d'affaires et palmares - */
#include "statistique.h"
#include "client.h"
#include "utils.h"

/* - CHIFFRE D'AFFAIRES - */
void calculerChiffreAffaires(Boutique *b, int mois, int annee, float *totalHT, float *totalTTC)
{
    int i;
    int j;
    Commande *commande;
    *totalHT = 0;
    *totalTTC = 0;
    for (i = 0; i < b->nbClients; i++)
    {
        for (j = 0; j < b->clients[i].nbCommandes; j++)
        {
            commande = &b->clients[i].commandes[j];
            if (commandeEstAnnulee(commande) == 0
                && (annee == 0 || commande->dateCommande.annee == annee)
                && (mois == 0 || commande->dateCommande.mois == mois))
            {
                *totalHT = *totalHT + commande->montantHT;
                *totalTTC = *totalTTC + commande->montantTTC;
            }
        }
    }
}
void afficherChiffreAffaires(Boutique *b)
{
    float totalHT;
    float totalTTC;
    afficherTitre("CHIFFRE D'AFFAIRES GLOBAL");
    calculerChiffreAffaires(b, 0, 0, &totalHT, &totalTTC);
    printf("  Chiffre d'affaires HT  : %.2f EUR\n", totalHT);
    printf("  Chiffre d'affaires TTC : %.2f EUR\n", totalTTC);
}
void afficherChiffreAffairesPeriode(Boutique *b)
{
    float totalHT;
    float totalTTC;
    int mois;
    int annee;

    afficherTitre("CHIFFRE D'AFFAIRES PAR PERIODE");
    annee = lireEntierBorne("  Annee (2000 a 2100) : ", 2000, 2100);
    mois = lireEntierBorne("  Mois (1 a 12, ou 0 pour toute l'annee) : ", 0, 12);
    calculerChiffreAffaires(b, mois, annee, &totalHT, &totalTTC);
    printf("  Chiffre d'affaires HT  : %.2f EUR\n", totalHT);
    printf("  Chiffre d'affaires TTC : %.2f EUR\n", totalTTC);
}
/* - TRI ET PALMARES - */
void trierClassement(Classement tab[], int taille)
{
    int i;
    int j;
    float tempValeur;
    char tempLibelle[130];
    for (i = 0; i < taille - 1; i++)
    {
        for (j = 0; j < taille - 1 - i; j++)
        {
            if (tab[j].valeur < tab[j + 1].valeur)
            {
                tempValeur = tab[j].valeur;
                tab[j].valeur = tab[j + 1].valeur;
                tab[j + 1].valeur = tempValeur;

                strcpy(tempLibelle, tab[j].libelle);
                strcpy(tab[j].libelle, tab[j + 1].libelle);
                strcpy(tab[j + 1].libelle, tempLibelle);
            }
        }
    }
}
int positionProduitDansCatalogue(Boutique *b, char reference[])
{
    int i;
    for (i = 0; i < b->nbProduits; i++)
    {
        if (strcmp(b->produits[i].reference, reference) == 0)
        {
            return i;
        }
    }
    return -1;
}
void ajouterVentesCommande(Boutique *b, Commande *commande, Classement tab[])
{
    int k;
    int p;
    for (k = 0; k < commande->nbLignes; k++)
    {
        p = positionProduitDansCatalogue(b, commande->lignes[k].refProduit);
        if (p != -1)
        {
            tab[p].valeur = tab[p].valeur + commande->lignes[k].quantite;
        }
    }
}
void afficherPalmaresProduits(Boutique *b)
{
    Classement *tab;
    int i;
    int j;
    int quantite;
    int nbAffiches = 0;

    afficherTitre("PALMARES PRODUITS (TOP 5)");
    if (b->nbProduits == 0)
    {
        printf("  Le catalogue est vide.\n");
    }
    else
    {
        tab = (Classement *) malloc(b->nbProduits * sizeof(Classement));
        if (tab == NULL)
        {
            afficherErreur("Memoire insuffisante.");
        }
        else
        {
            for (i = 0; i < b->nbProduits; i++)
            {
                strcpy(tab[i].libelle, b->produits[i].reference);
                strcat(tab[i].libelle, " - ");
                strcat(tab[i].libelle, b->produits[i].designation);
                tab[i].valeur = 0;
            }
            for (i = 0; i < b->nbClients; i++)
            {
                for (j = 0; j < b->clients[i].nbCommandes; j++)
                {
                    if (commandeEstAnnulee(&b->clients[i].commandes[j]) == 0)
                    {
                        ajouterVentesCommande(b, &b->clients[i].commandes[j], tab);
                    }
                }
            }
            trierClassement(tab, b->nbProduits);
            for (i = 0; i < TAILLE_PALMARES && i < b->nbProduits; i++)
            {
                if (tab[i].valeur > 0)
                {
                    quantite = tab[i].valeur;   /* float -> int */
                    printf("  %d. %s : %d vendus\n", i + 1, tab[i].libelle, quantite);
                    nbAffiches++;
                }
            }
            if (nbAffiches == 0)
            {
                printf("  Aucune vente enregistree.\n");
            }
            free(tab);
        }
    }
}

void afficherPalmaresClients(Boutique *b)
{
    Classement *tab;
    int i;
    int nb = 0;
    afficherTitre("PALMARES CLIENTS (PAR CA HT)");
    if (b->nbClients == 0)
    {
        printf("  Aucun client enregistre.\n");
    }
    else
    {
        tab = (Classement *) malloc(b->nbClients * sizeof(Classement));
        if (tab == NULL)
        {
            afficherErreur("Memoire insuffisante.");
        }
        else
        {
            for (i = 0; i < b->nbClients; i++)
            {
                if (b->clients[i].actif == 1)
                {
                    strcpy(tab[nb].libelle, b->clients[i].prenom);
                    strcat(tab[nb].libelle, " ");
                    strcat(tab[nb].libelle, b->clients[i].nom);
                    tab[nb].valeur = chiffreAffairesClient(&b->clients[i]);
                    nb++;
                }
            }
            trierClassement(tab, nb);
            for (i = 0; i < nb; i++)
            {
                printf("  %d. %s : %.2f EUR HT\n", i + 1, tab[i].libelle, tab[i].valeur);
            }
            if (nb == 0)
            {
                printf("  Aucun client actif.\n");
            }
            free(tab);
        }
    }
}
