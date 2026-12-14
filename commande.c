#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commande.h"
#include "client.h"
#include "produit.h"
#include "utils.h"

/* ========================== Calcul des montants ========================== */

/* Convertit des euros en centimes entiers : 79.90 devient 7990. */
int enCentimes(float montant)
{
    return (int)(montant * 100 + 0.5);
}

/* Renvoie le taux garanti par un code promo (0 si le code n'existe pas). */
int tauxDuCodePromo(char *code)
{
    int taux = 0;

    if (strcmp(code, "BIENVENUE") == 0)
    {
        taux = 5;
    }
    else if (strcmp(code, "FIDELE") == 0)
    {
        taux = 10;
    }
    else if (strcmp(code, "VIP") == 0)
    {
        taux = 15;
    }
    return taux;
}

/* Recalcule les montants d'une commande. Les calculs se font en centimes (entiers)
pour eviter les erreurs d'arrondi des float, puis on repasse en euros. */
void calculCommande(Commande *c)
{
    int i, brut, taux, remise, ht, tva, port;

    brut = 0;
    for (i = 0; i < c->nbLignes; i++)
    {
        brut += enCentimes(c->lignes[i].sousTotalHT);
    }

    if (brut >= 600 * 100)
    {
        taux = 15;
    }
    else if (brut >= 300 * 100)
    {
        taux = 10;
    }
    else if (brut >= 100 * 100)
    {
        taux = 5;
    }
    else
    {
        taux = 0;
    }
    if (tauxDuCodePromo(c->codePromo) > taux)
    {
        taux = tauxDuCodePromo(c->codePromo);
    }

    remise = (brut * taux + 50) / 100;
    ht = brut - remise;
    tva = (ht * 20 + 50) / 100;
    if (brut >= 60 * 100)
    {
        port = 0;
    }
    else
    {
        port = 590;
    }

    c->montantBrutHT = (float)brut / 100;
    c->tauxRemise = (float)taux;
    c->montantRemise = (float)remise / 100;
    c->montantHT = (float)ht / 100;
    c->montantTVA = (float)tva / 100;
    c->fraisPort = (float)port / 100;
    c->montantTTC = (float)(ht + tva + port) / 100;
}

/* ============================== Recherche ================================ */

/* Cherche une commande par son numero chez tous les clients (NULL si absente). */
Commande *trouverCommande(Boutique *b, int numero)
{
    int i, j;
    Commande *trouvee = NULL;

    for (i = 0; i < b->nbClients && trouvee == NULL; i++)
    {
        for (j = 0; j < b->clients[i].nbCommandes; j++)
        {
            if (b->clients[i].commandes[j].numero == numero)
            {
                trouvee = &b->clients[i].commandes[j];
            }
        }
    }
    return trouvee;
}

/* Demande un numero de commande et renvoie la commande (NULL si introuvable). */
Commande *choisirCommande(Boutique *b)
{
    int numero;
    Commande *c;

    numero = saisirEntier("Numero de la commande : ", 1, ID_MAX);
    c = trouverCommande(b, numero);
    if (c == NULL)
    {
        afficherErreur("Commande introuvable.");
    }
    return c;
}

/* Renvoie l'indice de la ligne qui porte cette reference (-1 si absente). */
int trouverLigne(Commande *c, char *reference)
{
    int i;
    int position = -1;

    for (i = 0; i < c->nbLignes && position == -1; i++)
    {
        if (strcmp(c->lignes[i].refProduit, reference) == 0)
        {
            position = i;
        }
    }
    return position;
}

/* ===================== Lignes, stock et points ============================ */

/* Ajoute une ligne (ou cumule la quantite si le produit y est deja). */
bool ajouterLigneCommande(Commande *c, Produit *p, int quantite)
{
    LigneCommande *tmp;
    LigneCommande *ligne;
    int position, nouvelleCapacite;
    bool succes = true;

    position = trouverLigne(c, p->reference);
    if (position != -1)
    {
        ligne = &c->lignes[position];
        ligne->quantite += quantite;
        ligne->sousTotalHT = (float)(ligne->quantite * enCentimes(ligne->prixUnitaireHT)) / 100;
    }
    else
    {
        if (c->nbLignes == c->capaciteLignes)
        {
            nouvelleCapacite = c->capaciteLignes * FACTEUR_CROISSANCE;
            tmp = (LigneCommande *)realloc(c->lignes, nouvelleCapacite * sizeof(LigneCommande));
            if (tmp == NULL)
            {
                succes = false;
            }
            else
            {
                c->lignes = tmp;
                c->capaciteLignes = nouvelleCapacite;
            }
        }
        if (succes)
        {
            ligne = &c->lignes[c->nbLignes];
            strcpy(ligne->refProduit, p->reference);
            strcpy(ligne->designation, p->designation);
            ligne->quantite = quantite;
            ligne->prixUnitaireHT = p->prixUnitaireHT;
            ligne->sousTotalHT = (float)(quantite * enCentimes(p->prixUnitaireHT)) / 100;
            c->nbLignes++;
        }
    }
    return succes;
}

/* Saisit une reference et une quantite en verifiant le stock restant.
Renvoie l'indice du produit choisi, ou -1 si l'utilisateur ignore la ligne. */
int saisirLigne(Boutique *b, int *quantite)
{
    char reference[TAILLE_BUFFER];
    int p, disponible;
    int resultat = -1;
    bool fini = false;

    while (!fini)
    {
        printf("  Reference (Entree pour ignorer) : ");
        lireLigne(reference, TAILLE_BUFFER);
        if (strlen(reference) == 0)
        {
            fini = true;
        }
        else
        {
            p = trouverProduit(b, reference);
            if (p == -1 || b->produits[p].actif == 0)
            {
                afficherErreur("Produit introuvable ou supprime.");
            }
            else
            {
                disponible = b->produits[p].quantiteStock;
                if (disponible <= 0)
                {
                    afficherErreur("Stock epuise pour ce produit.");
                }
                else
                {
                    printf("  Stock disponible : %d\n", disponible);
                    *quantite = saisirEntier("  Quantite (0 pour ignorer) : ", 0, disponible);
                    if (*quantite > 0)
                    {
                        resultat = p;
                    }
                    fini = true;
                }
            }
        }
    }
    return resultat;
}

/* Ajoute variation au stock du produit (negative pour sortir du stock). */
void ajusterStock(Boutique *b, char *reference, int variation)
{
    int p = trouverProduit(b, reference);

    if (p != -1)
    {
        b->produits[p].quantiteStock += variation;
    }
}

/* Remet en stock toutes les quantites d'une commande. */
void remettreStock(Boutique *b, Commande *c)
{
    int i;

    for (i = 0; i < c->nbLignes; i++)
    {
        ajusterStock(b, c->lignes[i].refProduit, c->lignes[i].quantite);
    }
}

/* Remplace les points de l'ancien total TTC par ceux du nouveau total. */
void recalculerPoints(Boutique *b, Commande *c, float ancienTTC)
{
    int position = trouverClientParId(b, c->idClient);

    if (position != -1)
    {
        retirerPointsFidelite(&b->clients[position], ancienTTC);
        ajouterPointsFidelite(&b->clients[position], c->montantTTC);
    }
}

/* ======================= Menu : creation et affichage ===================== */

/* Cree une commande : client, lignes (le stock baisse a chaque ligne), date, code promo, points. */
void creerCommande(Boutique *b)
{
    Commande cmd;
    Client *client;
    int position, nb, i, p, quantite;
    bool memoire = true;

    afficherTitre("CREATION D'UNE COMMANDE");
    if (b->nbProduits == 0)
    {
        afficherErreur("Le catalogue est vide.");
        return;
    }
    position = choisirClient(b);
    if (position == -1)
    {
        return;
    }
    client = &b->clients[position];

    nb = saisirEntier("Nombre de lignes : ", 1, b->nbProduits);
    cmd.lignes = (LigneCommande *)malloc(nb * sizeof(LigneCommande));
    if (cmd.lignes == NULL)
    {
        afficherErreur("Memoire insuffisante.");
        return;
    }
    cmd.nbLignes = 0;
    cmd.capaciteLignes = nb;
    cmd.codePromo[0] = '\0';

    for (i = 1; i <= nb && memoire; i++)
    {
        printf("Ligne %d sur %d\n", i, nb);
        p = saisirLigne(b, &quantite);
        if (p != -1)
        {
            memoire = ajouterLigneCommande(&cmd, &b->produits[p], quantite);
            if (memoire)
            {
                ajusterStock(b, b->produits[p].reference, -quantite);
            }
        }
    }
    if (!memoire || cmd.nbLignes == 0)
    {
        remettreStock(b, &cmd);
        free(cmd.lignes);
        if (memoire)
        {
            afficherErreur("Aucune ligne saisie : commande abandonnee.");
        }
        else
        {
            afficherErreur("Memoire insuffisante : commande abandonnee.");
        }
        return;
    }

    cmd.numero = b->numeroSuivant;
    cmd.idClient = client->idClient;
    saisirDate(&cmd.dateCommande, "Date de la commande :");
    strcpy(cmd.statut, "EN_COURS");
    cmd.adresseLivraison = client->adresse;
    saisirCodePromo(cmd.codePromo);
    calculCommande(&cmd);

    if (!ajouterCommandeAuClient(client, &cmd))
    {
        remettreStock(b, &cmd);
        free(cmd.lignes);
        afficherErreur("Memoire insuffisante : commande non creee.");
        return;
    }
    b->numeroSuivant++;
    ajouterPointsFidelite(client, cmd.montantTTC);
    enregistrerOperation(b, cmd.numero, "Creation", cmd.montantTTC);
    afficherSucces("Commande creee.");
    afficherDetailCommande(b, &cmd);
}

/* Affiche le detail d'une commande : lignes, remise, TVA, port et total TTC. */
void afficherDetailCommande(Boutique *b, Commande *c)
{
    int i, position;

    afficherSeparateur('=');
    printf("  COMMANDE %d\n", c->numero);
    afficherSeparateur('=');
    position = trouverClientParId(b, c->idClient);
    if (position != -1)
    {
        printf("Client : %d - %s %s\n", c->idClient,
               b->clients[position].prenom, b->clients[position].nom);
    }
    printf("Date : ");
    afficherDate(&c->dateCommande);
    printf("\n");
    printf("Statut : %s\n", c->statut);
    printf("Livraison : ");
    afficherAdresse(&c->adresseLivraison);
    printf("\n");
    afficherSeparateur('-');

    for (i = 0; i < c->nbLignes; i++)
    {
        printf("%d. %s - %s - %d x %.2f EUR = %.2f EUR\n", i + 1,
               c->lignes[i].refProduit, c->lignes[i].designation,
               c->lignes[i].quantite, c->lignes[i].prixUnitaireHT,
               c->lignes[i].sousTotalHT);
    }
    afficherSeparateur('-');

    printf("Montant brut HT : %.2f EUR\n", c->montantBrutHT);
    printf("Remise          : %.2f EUR (%.0f%%)\n", c->montantRemise, c->tauxRemise);
    printf("Montant HT      : %.2f EUR\n", c->montantHT);
    printf("TVA             : %.2f EUR (20%%)\n", c->montantTVA);
    printf("Frais de port   : %.2f EUR", c->fraisPort);
    if (c->fraisPort == 0)
    {
        printf(" (offerts)");
    }
    printf("\n");
    if (strlen(c->codePromo) > 0)
    {
        printf("Code promo      : %s\n", c->codePromo);
    }
    printf("TOTAL TTC       : %.2f EUR\n", c->montantTTC);
    afficherSeparateur('=');
}

/* Demande un numero de commande puis affiche son detail. */
void afficherUneCommande(Boutique *b)
{
    Commande *c;

    afficherTitre("AFFICHAGE D'UNE COMMANDE");
    c = choisirCommande(b);
    if (c != NULL)
    {
        afficherDetailCommande(b, c);
    }
}

/* ====================== Menu : modifier une commande ====================== */

/* Ajoute une ligne a une commande EN_COURS et retire la quantite du stock. */
void ajouterLigne(Boutique *b)
{
    Commande *c;
    char action[40];
    float ancienTTC;
    int p, quantite;

    afficherTitre("AJOUT D'UNE LIGNE");
    c = choisirCommande(b);
    if (c == NULL)
    {
        return;
    }
    if (strcmp(c->statut, "EN_COURS") != 0)
    {
        printf("[ERREUR] Modification impossible : la commande est %s.\n", c->statut);
        return;
    }

    p = saisirLigne(b, &quantite);
    if (p == -1)
    {
        printf("Aucune ligne ajoutee.\n");
        return;
    }
    ancienTTC = c->montantTTC;
    if (!ajouterLigneCommande(c, &b->produits[p], quantite))
    {
        afficherErreur("Memoire insuffisante : ligne non ajoutee.");
        return;
    }
    ajusterStock(b, b->produits[p].reference, -quantite);
    calculCommande(c);
    recalculerPoints(b, c, ancienTTC);

    strcpy(action, "Ligne ajoutee ");
    strcat(action, b->produits[p].reference);
    enregistrerOperation(b, c->numero, action, c->montantTTC);
    afficherSucces("Ligne ajoutee.");
    afficherDetailCommande(b, c);
}

/* Supprime une ligne d'une commande EN_COURS et remet la quantite en stock. */
void supprimerLigne(Boutique *b)
{
    Commande *c;
    char reference[12];
    char action[40];
    float ancienTTC;
    int i, position;

    afficherTitre("SUPPRESSION D'UNE LIGNE");
    c = choisirCommande(b);
    if (c == NULL)
    {
        return;
    }
    if (strcmp(c->statut, "EN_COURS") != 0)
    {
        printf("[ERREUR] Modification impossible : la commande est %s.\n", c->statut);
        return;
    }
    if (c->nbLignes == 1)
    {
        afficherErreur("Une commande garde au moins une ligne : annulez-la plutot.");
        return;
    }

    afficherDetailCommande(b, c);
    saisirChaine(reference, 12, "Reference de la ligne a supprimer : ");
    position = trouverLigne(c, reference);
    if (position == -1)
    {
        afficherErreur("Cette reference n'est pas dans la commande.");
        return;
    }

    ancienTTC = c->montantTTC;
    ajusterStock(b, reference, c->lignes[position].quantite);
    for (i = position; i < c->nbLignes - 1; i++)
    {
        c->lignes[i] = c->lignes[i + 1];
    }
    c->nbLignes--;
    calculCommande(c);
    recalculerPoints(b, c, ancienTTC);

    strcpy(action, "Ligne supprimee ");
    strcat(action, reference);
    enregistrerOperation(b, c->numero, action, c->montantTTC);
    afficherSucces("Ligne supprimee, stock remis a jour.");
    afficherDetailCommande(b, c);
}

/* Fait avancer le statut : EN_COURS -> EXPEDIEE -> LIVREE. */
void changerStatut(Boutique *b)
{
    Commande *c;
    char suivant[20];
    char action[40];

    afficherTitre("CHANGEMENT DE STATUT");
    c = choisirCommande(b);
    if (c == NULL)
    {
        return;
    }

    if (strcmp(c->statut, "EN_COURS") == 0)
    {
        strcpy(suivant, "EXPEDIEE");
    }
    else if (strcmp(c->statut, "EXPEDIEE") == 0)
    {
        strcpy(suivant, "LIVREE");
    }
    else
    {
        printf("[ERREUR] La commande est %s : son statut ne peut plus changer.\n", c->statut);
        return;
    }

    printf("Commande %d : %s -> %s\n", c->numero, c->statut, suivant);
    if (saisirOuiNon("Confirmer"))
    {
        strcpy(c->statut, suivant);
        strcpy(action, "Statut -> ");
        strcat(action, suivant);
        enregistrerOperation(b, c->numero, action, c->montantTTC);
        afficherSucces("Statut mis a jour.");
    }
    else
    {
        printf("Changement abandonne.\n");
    }
}

/* Annule une commande EN_COURS : stock remis, points retires. */
void annulerCommande(Boutique *b)
{
    Commande *c;
    int position;

    afficherTitre("ANNULATION D'UNE COMMANDE");
    c = choisirCommande(b);
    if (c == NULL)
    {
        return;
    }
    if (strcmp(c->statut, "EN_COURS") != 0)
    {
        printf("[ERREUR] Annulation impossible : la commande est %s.\n", c->statut);
        return;
    }

    if (saisirOuiNon("Confirmer l'annulation"))
    {
        remettreStock(b, c);
        position = trouverClientParId(b, c->idClient);
        if (position != -1)
        {
            retirerPointsFidelite(&b->clients[position], c->montantTTC);
        }
        strcpy(c->statut, "ANNULEE");
        enregistrerOperation(b, c->numero, "Annulation", c->montantTTC);
        afficherSucces("Commande annulee, stock remis a jour.");
    }
    else
    {
        printf("Annulation abandonnee.\n");
    }
}

/* ===================== Creativite : code promo, historique ================ */

/* Demande un code promo. Renvoie true et le copie dans dest s'il est valide,
false si l'utilisateur n'en saisit pas. */
bool saisirCodePromo(char *dest)
{
    char saisie[TAILLE_BUFFER];
    bool accepte = false;
    bool fini = false;

    while (!fini)
    {
        printf("Code promo (BIENVENUE, FIDELE ou VIP - Entree pour aucun) : ");
        lireLigne(saisie, TAILLE_BUFFER);
        if (strlen(saisie) == 0)
        {
            fini = true;
        }
        else if (tauxDuCodePromo(saisie) > 0)
        {
            strcpy(dest, saisie);
            accepte = true;
            fini = true;
        }
        else
        {
            afficherErreur("Code promo inconnu.");
        }
    }
    return accepte;
}

/* Applique un code promo a une commande EN_COURS (un seul code par commande,
on garde le meilleur taux entre le code et le palier). */
void appliquerCodePromo(Boutique *b)
{
    Commande *c;
    char code[12];
    char action[40];
    float ancienTTC, ancienTaux;

    afficherTitre("CODE PROMO");
    c = choisirCommande(b);
    if (c == NULL)
    {
        return;
    }
    if (strcmp(c->statut, "EN_COURS") != 0)
    {
        printf("[ERREUR] Modification impossible : la commande est %s.\n", c->statut);
        return;
    }
    if (strlen(c->codePromo) > 0)
    {
        printf("[ERREUR] Cette commande a deja le code promo %s.\n", c->codePromo);
        return;
    }
    if (!saisirCodePromo(code))
    {
        printf("Aucun code applique.\n");
        return;
    }

    ancienTTC = c->montantTTC;
    ancienTaux = c->tauxRemise;
    strcpy(c->codePromo, code);
    calculCommande(c);
    recalculerPoints(b, c, ancienTTC);

    strcpy(action, "Code promo ");
    strcat(action, code);
    enregistrerOperation(b, c->numero, action, c->montantTTC);
    if (c->tauxRemise > ancienTaux)
    {
        afficherSucces("Code promo applique.");
    }
    else
    {
        printf("Code enregistre, mais la remise actuelle est deja aussi avantageuse.\n");
    }
    afficherDetailCommande(b, c);
}

/* Ajoute une operation a l'historique (le tableau double quand il est plein). */
void enregistrerOperation(Boutique *b, int numeroCommande, char *action, float montantTTC)
{
    Operation *tmp;
    int nouvelleCapacite;

    if (b->nbOperations == b->capaciteOperations)
    {
        nouvelleCapacite = b->capaciteOperations * FACTEUR_CROISSANCE;
        tmp = (Operation *)realloc(b->historique, nouvelleCapacite * sizeof(Operation));
        if (tmp == NULL)
        {
            afficherErreur("Memoire insuffisante : operation non enregistree.");
            return;
        }
        b->historique = tmp;
        b->capaciteOperations = nouvelleCapacite;
    }
    b->historique[b->nbOperations].numeroCommande = numeroCommande;
    strcpy(b->historique[b->nbOperations].action, action);
    b->historique[b->nbOperations].montantTTC = montantTTC;
    b->nbOperations++;
}

/* Affiche toutes les operations faites depuis le lancement du programme. */
void afficherHistorique(Boutique *b)
{
    int i;

    afficherTitre("HISTORIQUE DES OPERATIONS");
    if (b->nbOperations == 0)
    {
        printf("Aucune operation depuis le lancement du programme.\n");
    }
    for (i = 0; i < b->nbOperations; i++)
    {
        printf("%d. Commande %d - %s - total TTC : %.2f EUR\n", i + 1,
               b->historique[i].numeroCommande, b->historique[i].action,
               b->historique[i].montantTTC);
    }
}

/* ======================== Donnees de demonstration ======================== */

/* Fabrique une commande de demo a partir de son modele et la range chez le client.
Le stock ne bouge pas : les stocks du catalogue sont deja ceux d'apres ces commandes.
Renvoie 1 si tout s'est bien passe, 0 sinon. */
int creerCommandeDemo(Boutique *b, CommandeDemo *modele)
{
    Commande cmd;
    int j, p;
    int position = trouverClientParId(b, modele->idClient);
    int succes = 0;
    bool lignesOk = true;

    if (position == -1)
    {
        return 0;
    }
    cmd.lignes = (LigneCommande *)malloc(modele->nbLignes * sizeof(LigneCommande));
    if (cmd.lignes == NULL)
    {
        return 0;
    }
    cmd.nbLignes = 0;
    cmd.capaciteLignes = modele->nbLignes;
    cmd.codePromo[0] = '\0';

    for (j = 0; j < modele->nbLignes && lignesOk; j++)
    {
        p = trouverProduit(b, modele->lignes[j].reference);
        if (p == -1)
        {
            lignesOk = false;
        }
        else
        {
            lignesOk = ajouterLigneCommande(&cmd, &b->produits[p], modele->lignes[j].quantite);
        }
    }

    if (lignesOk)
    {
        cmd.numero = b->numeroSuivant;
        cmd.idClient = modele->idClient;
        cmd.dateCommande = modele->date;
        strcpy(cmd.statut, modele->statut);
        cmd.adresseLivraison = b->clients[position].adresse;
        calculCommande(&cmd);
        if (ajouterCommandeAuClient(&b->clients[position], &cmd))
        {
            b->numeroSuivant++;
            if (strcmp(modele->statut, "ANNULEE") != 0)
            {
                ajouterPointsFidelite(&b->clients[position], cmd.montantTTC);
            }
            succes = 1;
        }
    }
    if (!succes)
    {
        free(cmd.lignes);
    }
    return succes;
}

/* Charge les 6 commandes de demo (1001 a 1006) : les 4 statuts, 4 commandes de
3 lignes ou plus, et la 1002 depasse 600 EUR HT. */
int chargerCommandesDemo(Boutique *b)
{
    CommandeDemo modeles[6] = {
        {1, {12, 3, 2026}, "LIVREE", 3,
            {{"PRD-0001", 3}, {"PRD-0006", 3}, {"PRD-0004", 2}}},
        {2, {25, 3, 2026}, "LIVREE", 3,
            {{"PRD-0003", 2}, {"PRD-0008", 4}, {"PRD-0004", 2}}},
        {3, {14, 4, 2026}, "EXPEDIEE", 3,
            {{"PRD-0005", 1}, {"PRD-0002", 1}, {"PRD-0001", 2}}},
        {4, {28, 10, 2026}, "EN_COURS", 1,
            {{"PRD-0006", 4}}},
        {1, {30, 10, 2026}, "EN_COURS", 5,
            {{"PRD-0003", 1}, {"PRD-0007", 2}, {"PRD-0001", 1}, {"PRD-0004", 1}, {"PRD-0006", 2}}},
        {5, {31, 10, 2026}, "ANNULEE", 2,
            {{"PRD-0008", 1}, {"PRD-0005", 2}}}
    };
    int i;
    int succes = 1;

    for (i = 0; i < 6 && succes; i++)
    {
        succes = creerCommandeDemo(b, &modeles[i]);
    }
    if (succes)
    {
        printf("%d commandes chargees\n", i);
    }
    return succes;
}
