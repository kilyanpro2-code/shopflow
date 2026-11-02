/* ==========================================================================
 * menu.c - Squelette de demarrage pour tester le projet (XTI101)
 * --------------------------------------------------------------------------
 * BUT : un programme qui COMPIL ET TOURNE en 1 commande, des le premier jour.
 *
 *
 * CONTENU : navigation complete (4 sous-menus) + bouchons [STUB] pour
 * chaque fonctionnalite. Vous devez changer les stubs,
 * un par un, par leurs vraies fonctions ecrites dans leurs modules :
 *
 * Le cycle de travail (à répéter pour chaque fonctionnalité)
 * Copy1. CHOISIR une fonctionnalité du menu           (ex. « ajouter un produit »)
 * 2. ÉCRIRE la fonction dans son module           (produit.c)
 * 3. DÉCLARER le prototype dans son header        (produit.h)
 * 4. INCLURE le header dans menu_rapide.c         (#include "produit.h")
 * 5. SUPPRIMER le stub correspondant              (la ligne [STUB] ajouterProduit)
 * 6. RECOMPILER et tester
 *
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "produit.h"
#include "initialisation.h"
#include "utils.h"


/* ==========================================================================
 * STUBS : affichent un message pour PROUVER que l'appel arrive.
 * A REMPLACER par les vraies fonctions des modules au fil des seances.
 * ========================================================================== */



/* --- Module CLIENTS ------------------------------------------------------- */
void ajouterClient(void)       { printf("  [STUB] ajouterClient - a implementer dans client.c\n"); }
void modifierClient(void)      { printf("  [STUB] modifierClient - a implementer dans client.c\n"); }
void supprimerClient(void)     { printf("  [STUB] supprimerClient - a implementer dans client.c\n"); }
void afficherListeClients(void){ printf("  [STUB] afficherListeClients - a implementer dans client.c\n"); }

/* --- Module COMMANDES ----------------------------------------------------- */
void creerCommande(void)       { printf("  [STUB] creerCommande - a implementer dans commande.c\n"); }
void afficherUneCommande(void) { printf("  [STUB] afficherUneCommande - a implementer dans commande.c\n"); }

/* --- Module STATISTIQUES -------------------------------------------------- */
void afficherChiffreAffaires(void) { printf("  [STUB] afficherChiffreAffaires - a implementer dans statistique.c\n"); }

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

static void menuClients(void)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES CLIENTS =====\n");
        printf("  1. Ajouter un client\n");
        printf("  2. Modifier un client\n");
        printf("  3. Supprimer un client\n");
        printf("  4. Afficher la liste des clients\n");
        printf("  0. Retour au menu principal\n");
        choix = saisirEntier("  Votre choix : ", 0, 4);

        switch (choix)
        {
            case 1: ajouterClient();        break;
            case 2: modifierClient();       break;
            case 3: supprimerClient();      break;
            case 4: afficherListeClients(); break;
            case 0:                         break;
            default: printf("  [!] Choix invalide.\n"); break;
        }
    } while (choix != 0);
}

static void menuCommandes(void)
{
    int choix;
    do
    {
        printf("\n===== GESTION DES COMMANDES =====\n");
        printf("  1. Creer une commande\n");
        printf("  2. Afficher une commande\n");
        printf("  0. Retour au menu principal\n");
        choix = saisirEntier("  Votre choix : ", 0, 2);

        switch (choix)
        {
            case 1: creerCommande();       break;
            case 2: afficherUneCommande(); break;
            case 0:                        break;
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
        printf("  2. Alertes de stock\n");
        printf("  0. Retour au menu principal\n");
        choix = saisirEntier("  Votre choix : ", 0, 2);

        switch (choix)
        {
            case 1: afficherChiffreAffaires(); break;
            case 2: afficherAlertesStock(b); break;
            case 0:                            break;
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
    printf("  SHOPFLOW - Boutique en ligne (squelette)\n");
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
            case 2: menuClients();      break;
            case 3: menuCommandes();    break;
            case 4: menuStatistiques(&boutique); break;
            case 0: printf("\n  Au revoir !\n"); break;
            default: printf("  [!] Choix invalide.\n"); break;
        }
    } while (choix != 0);
    detruireBoutique(&boutique);
    return EXIT_SUCCESS;
}
