
// Created by Phat on 02/11/2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "client.h"
#include "utils.h"

/* ============================ Recherche ============================ */

int trouverClientParId(Boutique *b, int idClient)
{
    int i;
    int position = -1;

    for (i = 0; i < b->nbClients && position == -1; i++)
    {
        if (b->clients[i].idClient == idClient)
        {
            position = i;
        }
    }
    return position;
}

int trouverClientParEmail(Boutique *b, char *email)
{
    int i;
    int position = -1;

    for (i = 0; i < b->nbClients && position == -1; i++)
    {
        if (strcmp(b->clients[i].email, email) == 0)
        {
            position = i;
        }
    }
    return position;
}

int choisirClient(Boutique *b)
{
    int id, position;

    id = saisirEntier("Id du client : ", 1, ID_MAX);
    position = trouverClientParId(b, id);
    if (position != -1)
    {
        if (b->clients[position].actif == 0)
        {
            position = -1;
        }
    }
    if (position == -1)
    {
        afficherErreur("Client introuvable.");
    }
    return position;
}

/* ======================= Gestion des clients ======================= */

bool insererClient(Boutique *b, Client *nouveau)
{
    Client *tmp;
    Client *c;
    int nouvelleCapacite;
    bool succes = true;

    if (b->nbClients == b->capaciteClients)
    {
        if (b->capaciteClients == 0)
        {
            nouvelleCapacite = CAPACITE_INITIALE_CLIENTS;
            tmp = (Client *)malloc(nouvelleCapacite * sizeof(Client));
        }
        else
        {
            nouvelleCapacite = b->capaciteClients * FACTEUR_CROISSANCE;
            tmp = (Client *)realloc(b->clients, nouvelleCapacite * sizeof(Client));
        }

        if (tmp == NULL)
        {
            succes = false;
        }
        else
        {
            b->clients = tmp;
            b->capaciteClients = nouvelleCapacite;
        }
    }

    if (succes)
    {
        c = &b->clients[b->nbClients];
        *c = *nouveau;
        c->idClient = b->idClientSuivant;
        c->pointsFidelite = 0;
        c->nbCommandes = 0;
        c->capaciteCommandes = 0;
        c->commandes = NULL;
        c->actif = 1;
        b->idClientSuivant++;
        b->nbClients++;
    }
    return succes;
}

void ajouterClient(Boutique *b)
{
    Client nouveau;
    bool emailLibre;

    afficherTitre("AJOUT D'UN CLIENT");
    saisirChaine(nouveau.nom, TAILLE_NOM, "Nom : ");
    saisirChaine(nouveau.prenom, TAILLE_PRENOM, "Prenom : ");

    do
    {
        saisirEmail(nouveau.email, TAILLE_EMAIL);
        emailLibre = false;
        if (trouverClientParEmail(b, nouveau.email) == -1)
        {
            emailLibre = true;
        }
        else
        {
            afficherErreur("Cet email est deja utilise.");
        }
    } while (!emailLibre);

    saisirTelephone(nouveau.telephone);
    saisirAdresse(&nouveau.adresse);

    if (insererClient(b, &nouveau))
    {
        printf("[OK] Client cree avec l'id %d.\n", b->idClientSuivant - 1);
    }
    else
    {
        afficherErreur("Memoire insuffisante : client non ajoute.");
    }
}

void modifierClient(Boutique *b)
{
    int position, choix, autre;
    char email[TAILLE_EMAIL];
    Client *c;
    bool emailLibre;

    afficherTitre("MODIFICATION D'UN CLIENT");
    position = choisirClient(b);

    if (position != -1)
    {
        c = &b->clients[position];
        printf("1. Nom\n2. Prenom\n3. Email\n4. Telephone\n5. Adresse de livraison\n");
        choix = saisirEntier("Que modifier ? ", 1, 5);

        switch (choix)
        {
            case 1:
            {
                saisirChaine(c->nom, TAILLE_NOM, "Nouveau nom : ");
                break;
            }
            case 2:
            {
                saisirChaine(c->prenom, TAILLE_PRENOM, "Nouveau prenom : ");
                break;
            }
            case 3:
            {
                do
                {
                    saisirEmail(email, TAILLE_EMAIL);
                    autre = trouverClientParEmail(b, email);
                    emailLibre = true;
                    if (autre != -1 && autre != position)
                    {
                        emailLibre = false;
                        afficherErreur("Cet email est deja utilise.");
                    }
                } while (!emailLibre);
                strcpy(c->email, email);
                break;
            }
            case 4:
            {
                saisirTelephone(c->telephone);
                break;
            }
            case 5:
            {
                saisirAdresse(&c->adresse);
                break;
            }
            default:
            {
                afficherErreur("Choix invalide.");
                break;
            }
        }
        afficherSucces("Client modifie.");
    }
}

void supprimerClient(Boutique *b)
{
    int position;

    afficherTitre("SUPPRESSION D'UN CLIENT");
    position = choisirClient(b);

    if (position != -1)
    {
        if (nbCommandesNonAnnulees(&b->clients[position]) > 0)
        {
            afficherErreur("Suppression refusee : ce client a des commandes non annulees.");
        }
        else if (saisirOuiNon("Confirmer la suppression"))
        {
            b->clients[position].actif = 0;
            afficherSucces("Client supprime.");
        }
        else
        {
            printf("Suppression annulee.\n");
        }
    }
}

/* ============================ Affichage ============================ */

void afficherFicheClient(Client *c)
{
    int i;

    afficherSeparateur('-');
    printf("Client %d : %s %s\n", c->idClient, c->prenom, c->nom);
    printf("Email : %s\n", c->email);
    printf("Telephone : %s\n", c->telephone);
    printf("Adresse : ");
    afficherAdresse(&c->adresse);
    printf("\n");
    printf("Points de fidelite : %d\n", c->pointsFidelite);
    printf("Chiffre d'affaires HT : ");
    afficherMontant(chiffreAffairesClient(c));
    printf("\n");

    printf("Commandes (%d) :\n", c->nbCommandes);
    if (c->nbCommandes == 0)
    {
        printf("  Aucune commande.\n");
    }
    for (i = 0; i < c->nbCommandes; i++)
    {
        printf("  Commande %d du ", c->commandes[i].numero);
        afficherDate(&c->commandes[i].dateCommande);
        printf(" - %s - %d ligne(s) - total TTC : ",
               c->commandes[i].statut, c->commandes[i].nbLignes);
        afficherMontant(c->commandes[i].montantTTC);
        printf("\n");
    }
    afficherSeparateur('-');
}

void afficherListeClients(Boutique *b)
{
    int i;
    int nbAffiches = 0;

    afficherTitre("LISTE DES CLIENTS");
    printf("Id\tClient");
    afficherEspaces(LARGEUR_NOM_LISTE - 6);
    printf("Commandes\tCA HT\n");
    afficherSeparateur('-');

    for (i = 0; i < b->nbClients; i++)
    {
        if (b->clients[i].actif == 1)
        {
            printf("%d\t%s %s", b->clients[i].idClient,
                   b->clients[i].prenom, b->clients[i].nom);
            afficherEspaces(LARGEUR_NOM_LISTE - 1 - (int)strlen(b->clients[i].prenom)
                            - (int)strlen(b->clients[i].nom));
            printf("%d\t\t", b->clients[i].nbCommandes);
            afficherMontant(chiffreAffairesClient(&b->clients[i]));
            printf("\n");
            nbAffiches++;
        }
    }
    if (nbAffiches == 0)
    {
        printf("Aucun client enregistre.\n");
    }
}

void afficherClient(Boutique *b)
{
    int position;

    afficherTitre("FICHE CLIENT");
    position = choisirClient(b);
    if (position != -1)
    {
        afficherFicheClient(&b->clients[position]);
    }
}

/* ======================= Commandes et fidelite ===================== */

bool ajouterCommandeAuClient(Client *c, Commande *cmd)
{
    Commande *tmp;
    int nouvelleCapacite;
    bool succes = true;

    if (c->nbCommandes == c->capaciteCommandes)
    {
        if (c->capaciteCommandes == 0)
        {
            nouvelleCapacite = CAPACITE_INITIALE_COMMANDES;
            tmp = (Commande *)malloc(nouvelleCapacite * sizeof(Commande));
        }
        else
        {
            nouvelleCapacite = c->capaciteCommandes * FACTEUR_CROISSANCE;
            tmp = (Commande *)realloc(c->commandes, nouvelleCapacite * sizeof(Commande));
        }

        if (tmp == NULL)
        {
            succes = false;
        }
        else
        {
            c->commandes = tmp;
            c->capaciteCommandes = nouvelleCapacite;
        }
    }

    if (succes)
    {
        c->commandes[c->nbCommandes] = *cmd;
        c->nbCommandes++;
    }
    return succes;
}

int nbCommandesNonAnnulees(Client *c)
{
    int i;
    int nb = 0;

    for (i = 0; i < c->nbCommandes; i++)
    {
        if (strcmp(c->commandes[i].statut, "ANNULEE") != 0)
        {
            nb++;
        }
    }
    return nb;
}

float chiffreAffairesClient(Client *c)
{
    int i;
    float total = 0;

    for (i = 0; i < c->nbCommandes; i++)
    {
        if (strcmp(c->commandes[i].statut, "ANNULEE") != 0)
        {
            total += c->commandes[i].montantHT;
        }
    }
    return total;
}

void ajouterPointsFidelite(Client *c, float montantTTC)
{
    c->pointsFidelite += (int)(montantTTC / 10);
}

void retirerPointsFidelite(Client *c, float montantTTC)
{
    c->pointsFidelite -= (int)(montantTTC / 10);
    if (c->pointsFidelite < 0)
    {
        c->pointsFidelite = 0;
    }
}

void libererClient(Client *c)
{
    int j;

    if (c->commandes != NULL)
    {
        for (j = 0; j < c->nbCommandes; j++)
        {
            if (c->commandes[j].lignes != NULL)
            {
                free(c->commandes[j].lignes);
                c->commandes[j].lignes = NULL;
            }
        }
        free(c->commandes);
        c->commandes = NULL;
    }
    c->nbCommandes = 0;
    c->capaciteCommandes = 0;
}
