//
// Created by Phat on 02/11/2026.
//
#include "statistique.h"
#include "client.h"
#include "utils.h"

/* ================================ Tri ================================ */

void trierRangsDecroissant(int *rang, float *valeurs, int n)
{
    int i, j, max, temp;

    for (i = 0; i < n - 1; i++)
    {
        max = i;
        for (j = i + 1; j < n; j++)
        {
            if (valeurs[rang[j]] > valeurs[rang[max]])
            {
                max = j;
            }
        }
        if (max != i)
        {
            temp = rang[i];
            rang[i] = rang[max];
            rang[max] = temp;
        }
    }
}

/* ========================= Chiffre d'affaires ======================== */

void calculerChiffreAffaires(Boutique *b, int mois, int annee, float *ht, float *ttc)
{
    int i, j;
    Commande *cmd;
    bool retenue;

    *ht = 0;
    *ttc = 0;

    for (i = 0; i < b->nbClients; i++)
    {
        for (j = 0; j < b->clients[i].nbCommandes; j++)
        {
            cmd = &b->clients[i].commandes[j];
            retenue = true;
            if (strcmp(cmd->statut, "ANNULEE") == 0)
            {
                retenue = false;
            }
            if (annee != TOUTES_ANNEES && cmd->dateCommande.annee != annee)
            {
                retenue = false;
            }
            if (mois != TOUS_MOIS && cmd->dateCommande.mois != mois)
            {
                retenue = false;
            }
            if (retenue)
            {
                *ht += cmd->montantHT;
                *ttc += cmd->montantTTC;
            }
        }
    }
}

void afficherChiffreAffaires(Boutique *b)
{
    float ht, ttc;

    afficherTitre("CHIFFRE D'AFFAIRES DE LA BOUTIQUE");
    calculerChiffreAffaires(b, TOUS_MOIS, TOUTES_ANNEES, &ht, &ttc);
    printf("Total HT  : ");
    afficherMontant(ht);
    printf("\nTotal TTC : ");
    afficherMontant(ttc);
    printf("\n");
}

void afficherChiffreAffairesPeriode(Boutique *b)
{
    int mois, annee;
    float ht, ttc;

    afficherTitre("CHIFFRE D'AFFAIRES PAR PERIODE");
    annee = saisirEntier("Annee : ", ANNEE_MIN, ANNEE_MAX);
    mois = saisirEntier("Mois (1-12, 0 pour toute l'annee) : ", 0, 12);

    calculerChiffreAffaires(b, mois, annee, &ht, &ttc);
    if (mois == TOUS_MOIS)
    {
        printf("Annee %d\n", annee);
    }
    else
    {
        printf("Mois %d/%d\n", mois, annee);
    }
    printf("Total HT  : ");
    afficherMontant(ht);
    printf("\nTotal TTC : ");
    afficherMontant(ttc);
    printf("\n");
}

/* ============================== Palmares ============================= */

int indexProduitParReference(Boutique *b, char *reference)
{
    int i;
    int position = -1;

    for (i = 0; i < b->nbProduits && position == -1; i++)
    {
        if (strcmp(b->produits[i].reference, reference) == 0)
        {
            position = i;
        }
    }
    return position;
}

void afficherPalmaresProduits(Boutique *b)
{
    float *ventes = NULL;
    int *rang = NULL;
    int i, j, k, p;
    int nbAffiches = 0;
    Commande *cmd;

    afficherTitre("PALMARES DES PRODUITS");

    if (b->nbProduits == 0)
    {
        printf("Aucun produit au catalogue.\n");
    }
    else
    {
        ventes = (float *)calloc(b->nbProduits, sizeof(float));
        rang = (int *)malloc(b->nbProduits * sizeof(int));

        if (ventes == NULL || rang == NULL)
        {
            afficherErreur("Memoire insuffisante.");
        }
        else
        {
            /* 1. Quantite vendue de chaque produit (commandes annulees exclues) */
            for (i = 0; i < b->nbClients; i++)
            {
                for (j = 0; j < b->clients[i].nbCommandes; j++)
                {
                    cmd = &b->clients[i].commandes[j];
                    if (strcmp(cmd->statut, "ANNULEE") != 0)
                    {
                        for (k = 0; k < cmd->nbLignes; k++)
                        {
                            p = indexProduitParReference(b, cmd->lignes[k].refProduit);
                            if (p != -1)
                            {
                                ventes[p] += cmd->lignes[k].quantite;
                            }
                        }
                    }
                }
            }

            /* 2. Tri des indices de produits par quantite decroissante */
            for (i = 0; i < b->nbProduits; i++)
            {
                rang[i] = i;
            }
            trierRangsDecroissant(rang, ventes, b->nbProduits);

            /* 3. Affichage des meilleures ventes */
            for (i = 0; i < b->nbProduits; i++)
            {
                p = rang[i];
                if (nbAffiches < TAILLE_PODIUM && ventes[p] > 0)
                {
                    nbAffiches++;
                    printf("%d.\t%s\t%s\t%d vendu(s)\n", nbAffiches,
                           b->produits[p].reference, b->produits[p].designation,
                           (int)ventes[p]);
                }
            }
            if (nbAffiches == 0)
            {
                printf("Aucune vente enregistree.\n");
            }
        }

        if (ventes != NULL)
        {
            free(ventes);
            ventes = NULL;
        }
        if (rang != NULL)
        {
            free(rang);
            rang = NULL;
        }
    }
}

void afficherPalmaresClients(Boutique *b)
{
    float *ca = NULL;
    int *rang = NULL;
    int i, c;
    int nbAffiches = 0;

    afficherTitre("PALMARES DES CLIENTS");

    if (b->nbClients == 0)
    {
        printf("Aucun client enregistre.\n");
    }
    else
    {
        ca = (float *)malloc(b->nbClients * sizeof(float));
        rang = (int *)malloc(b->nbClients * sizeof(int));

        if (ca == NULL || rang == NULL)
        {
            afficherErreur("Memoire insuffisante.");
        }
        else
        {
            /* 1. Chiffre d'affaires de chaque client et indices de depart */
            for (i = 0; i < b->nbClients; i++)
            {
                ca[i] = chiffreAffairesClient(&b->clients[i]);
                rang[i] = i;
            }

            /* 2. Tri des indices de clients par chiffre d'affaires decroissant */
            trierRangsDecroissant(rang, ca, b->nbClients);

            /* 3. Affichage des clients qui ont genere du chiffre d'affaires */
            for (i = 0; i < b->nbClients; i++)
            {
                c = rang[i];
                if (ca[c] > 0)
                {
                    nbAffiches++;
                    printf("%d.\t%s %s\t%d commande(s)\t", nbAffiches,
                           b->clients[c].prenom, b->clients[c].nom,
                           nbCommandesNonAnnulees(&b->clients[c]));
                    afficherMontant(ca[c]);
                    printf("\n");
                }
            }
            if (nbAffiches == 0)
            {
                printf("Aucun chiffre d'affaires enregistre.\n");
            }
        }

        if (ca != NULL)
        {
            free(ca);
            ca = NULL;
        }
        if (rang != NULL)
        {
            free(rang);
            rang = NULL;
        }
    }
}
