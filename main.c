/* main.c - point d'entrée de ShopFlow : crée la boutique avec les données de démo,
affiche les menus, puis libère toute la mémoire à la fin. */

#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "produit.h"
#include "initialisation.h"
#include "utils.h"
#include "client.h"
#include "statistique.h"
#include "commande.h"

/* ==========================================================================
 * SOUS-MENUS : un seul motif a retenir, applique 4 fois.
 * Pour ajouter une fonctionnalite : un printf + un case + la borne max.
 * ========================================================================== */

static void menuProduits(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES PRODUITS =====\n");
        printf("  1. Ajouter un produit\n");
        printf("  2. Modifier un produit\n");
        printf("  3. Supprimer un produit\n");
        printf("  4. Afficher le catalogue\n");
        printf("  5. Rechercher un produit\n");
        printf("  0. Retour au menu principal\n");
        choix = saisirEntier("  Votre choix : ", 0, 5);

        switch (choix)
        {
            case 1: ajouterProduit(b);    break;
            case 2: modifierProduit(b);   break;
            case 3: supprimerProduit(b);  break;
            case 4: afficherCatalogue(b); break;
            case 5: rechercherProduit(b); break;
            case 0:                      break; /* retour automatique */
            default: printf("  [!] Choix invalide.\n"); break;
        }
    } while (choix != 0);
}

static void menuClients(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES CLIENTS =====\n");
        printf("  1. Ajouter un client\n");
        printf("  2. Modifier un client\n");
        printf("  3. Supprimer un client\n");
        printf("  4. Afficher la liste des clients\n");
        printf("  5. Afficher la fiche d'un client\n");
        printf("  0. Retour au menu principal\n");
        choix = saisirEntier("  Votre choix : ", 0, 5);

        switch (choix)
        {
            case 1: ajouterClient(b);        break;
            case 2: modifierClient(b);       break;
            case 3: supprimerClient(b);      break;
            case 4: afficherListeClients(b); break;
            case 5: afficherClient(b);       break;
            case 0:                          break;
            default: printf("  [!] Choix invalide.\n"); break;
        }
    }
    while (choix != 0);
}
static void menuCommandes(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES COMMANDES =====\n");
        printf("  1. Creer une commande\n");
        printf("  2. Afficher une commande\n");
        printf("  3. Ajouter une ligne a une commande\n");
        printf("  4. Supprimer une ligne d'une commande\n");
        printf("  5. Changer le statut d'une commande\n");
        printf("  6. Annuler une commande\n");
        printf("  7. Appliquer un code promo\n");
        printf("  8. Afficher l'historique des operations\n");
        printf("  0. Retour au menu principal\n");
        choix = saisirEntier("  Votre choix : ", 0, 8);

        switch (choix)
        {
            case 1: creerCommande(b);         break;
            case 2: afficherUneCommande(b);   break;
            case 3: ajouterLigne(b);          break;
            case 4: supprimerLigne(b);        break;
            case 5: changerStatut(b);         break;
            case 6: annulerCommande(b);       break;
            case 7: appliquerCodePromo(b);    break;
            case 8: afficherHistorique(b);    break;
            case 0:                           break;
            default: printf("  [!] Choix invalide.\n"); break;
        }
    } while (choix != 0);
}

static void menuStatistiques(Boutique *b)
{
    int choix;
    do
    {
        printf("\n===== STATISTIQUES =====\n");
        printf("  1. Chiffre d'affaires global\n");
        printf("  2. Chiffre d'affaires par periode\n");
        printf("  3. Palmares des produits\n");
        printf("  4. Palmares des clients\n");
        printf("  5. Alertes de stock\n");
        printf("  0. Retour au menu principal\n");
        choix = saisirEntier("  Votre choix : ", 0, 5);

        switch (choix)
        {
            case 1: afficherChiffreAffaires(b);        break;
            case 2: afficherChiffreAffairesPeriode(b); break;
            case 3: afficherPalmaresProduits(b);       break;
            case 4: afficherPalmaresClients(b);        break;
            case 5: afficherAlertesStock(b);           break;
            case 0:                                    break;
            default: printf("  [!] Choix invalide.\n"); break;
        }
    } while (choix != 0);
}

/* ==========================================================================
 * PROGRAMME PRINCIPAL
 * ========================================================================== */
int main(void) {
    int choix;
    Boutique boutique;
    if (initialiserDonneesTest(&boutique) == 0)
    {
        printf("Erreur memoire\n");
        return 1;
    }

    printf("==============================================\n");
    printf("  SHOPFLOW - Boutique en ligne\n");
    printf("==============================================\n");

    do
    {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("  1. Gestion des produits\n");
        printf("  2. Gestion des clients\n");
        printf("  3. Gestion des commandes\n");
        printf("  4. Statistiques\n");
        printf("  0. Quitter\n");
        choix = saisirEntier(" Votre choix : ", 0, 4);

        switch (choix)
        {
            case 1: menuProduits(&boutique);     break;
            case 2: menuClients(&boutique);      break;
            case 3: menuCommandes(&boutique);    break;
            case 4: menuStatistiques(&boutique); break;
            case 0: printf("\n  Au revoir !\n"); break;
            default: printf("  [!] Choix invalide.\n"); break;
        }
    } while (choix != 0);
    detruireBoutique(&boutique);
    return EXIT_SUCCESS;
}
