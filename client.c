//
// Created by Phat on 02/11/2026.
//
/* - Gestion des clients - */
#include "client.h"
#include "utils.h"

#define TAILLE_NOM 50
#define TAILLE_PRENOM 50
#define TAILLE_EMAIL 80
#define TAILLE_TELEPHONE 15
#define TAILLE_RUE 80
#define TAILLE_VILLE 50
#define TAILLE_CODE_POSTAL 6
#define TAILLE_PAYS 50
/* - OUTILS UTILISABLES PAR LES AUTRES MODULE - */
int trouverIndiceClient(Boutique *b, int idClient){
    int i;
    for (i = 0; i < b->nbClients; i++){
        if (b->clients[i].idClient == idClient){
            return i;
        }
    }
    return -1;
}
int commandeEstAnnulee(Commande *commande){
    if (strcmp(commande->statut, "ANNULEE") == 0){
        return 1;
    }
    return 0;
}
float chiffreAffairesClient(Client *client){
    int i;
    float total = 0;
    for (i = 0; i < client->nbCommandes; i++){
        if (commandeEstAnnulee(&client->commandes[i]) == 0){
            total = total + client->commandes[i].montantHT;
        }
    }
    return total;
}
int calculerPointsFidelite(float montantTTC){
    int points;
    points = (int) (montantTTC / 10);
    return points;
}
void ajouterPointsFidelite(Client *client, int points){
    client->pointsFidelite = client->pointsFidelite + points;
}
void retirerPointsFidelite(Client *client, int points){
    client->pointsFidelite = client->pointsFidelite - points;
    if (client->pointsFidelite < 0){
        client->pointsFidelite = 0;
    }
}
void afficherAdresse(Adresse *adresse){
    printf("%s, %s %s, %s", adresse->rue, adresse->codePostal, adresse->ville, adresse->pays);
}
/* - FONCTIONS INTERNES AU MODULE - */
int agrandirTableauClients(Boutique *b){
    int nouvelleCapacite;
    Client *nouveauTableau;
    if (b->clients == NULL){
        nouvelleCapacite = 4;
        nouveauTableau = (Client *) malloc(nouvelleCapacite * sizeof(Client));
    }
    else{
        nouvelleCapacite = b->capaciteClients * 2;
        nouveauTableau = (Client *) realloc(b->clients, nouvelleCapacite * sizeof(Client));
    }
    if (nouveauTableau == NULL)   /* en cas d'echec, b->clients n'a pas ete touche */{
        afficherErreur("Memoire insuffisante.");
        return 0;
    }
    b->clients = nouveauTableau;
    b->capaciteClients = nouvelleCapacite;
    return 1;
}
int emailDejaUtilise(Boutique *b, char email[], int idAIgnorer){
    int i;
    for (i = 0; i < b->nbClients; i++){
        if (b->clients[i].idClient != idAIgnorer && strcmp(b->clients[i].email, email) == 0){
            return 1;
        }
    }
    return 0;
}
void saisirEmailUnique(Boutique *b, Client *client){
    int dejaPris;
    do{
        lireEmail("  Email : ", client->email, TAILLE_EMAIL);
        dejaPris = emailDejaUtilise(b, client->email, client->idClient);
        if (dejaPris == 1){
            afficherErreur("Cet email est deja utilise.");
        }
    } while (dejaPris == 1);
}
void saisirAdresse(Adresse *adresse)
{
    lireTexte("  Rue : ", adresse->rue, TAILLE_RUE);
    lireTexte("  Ville : ", adresse->ville, TAILLE_VILLE);
    lireChiffres("  Code postal (5 chiffres) : ", adresse->codePostal, TAILLE_CODE_POSTAL, 5);
    lireTexte("  Pays : ", adresse->pays, TAILLE_PAYS);
}
int choisirClient(Boutique *b)
{
    int id;
    int indice;

    id = lireEntier("  Numero du client : ");
    indice = trouverIndiceClient(b, id);
    if (indice == -1 || b->clients[indice].actif == 0){
        afficherErreur("Client introuvable.");
        return -1;
    }
    return indice;
}

/* - FONCTIONS DU MENU CLIENTS - */
void ajouterClient(Boutique *b){
    Client *nouveau;
    int placeDisponible = 1;
    afficherTitre("AJOUTER UN CLIENT");
    if (b->nbClients == b->capaciteClients){
        placeDisponible = agrandirTableauClients(b);
    }
    if (placeDisponible == 1){
        nouveau = &b->clients[b->nbClients];
        nouveau->idClient = b->idClientSuivant;
        lireTexte("  Nom : ", nouveau->nom, TAILLE_NOM);
        lireTexte("  Prenom : ", nouveau->prenom, TAILLE_PRENOM);
        saisirEmailUnique(b, nouveau);
        lireChiffres("  Telephone (10 chiffres) : ", nouveau->telephone, TAILLE_TELEPHONE, 10);
        saisirAdresse(&nouveau->adresse);

        nouveau->pointsFidelite = 0;
        nouveau->nbCommandes = 0;
        nouveau->capaciteCommandes = 0;
        nouveau->commandes = NULL;
        nouveau->actif = 1;

        b->nbClients++;
        b->idClientSuivant++;
        printf("  Client ajoute avec le numero %d.\n", nouveau->idClient);
    }
}
void modifierClient(Boutique *b){
    int indice;
    int choix;
    Client *client;
    afficherTitre("MODIFIER UN CLIENT");
    indice = choisirClient(b);
    if (indice != -1){
        client = &b->clients[indice];
        do{
            printf("\n  Client %d : %s %s\n", client->idClient, client->prenom, client->nom);
            printf("  1. Modifier le nom\n");
            printf("  2. Modifier le prenom\n");
            printf("  3. Modifier l'email\n");
            printf("  4. Modifier le telephone\n");
            printf("  5. Modifier l'adresse\n");
            printf("  0. Terminer\n");
            choix = lireEntierBorne("  Votre choix : ", 0, 5);
            switch (choix){
                case 1: lireTexte("  Nouveau nom : ", client->nom, TAILLE_NOM); break;
                case 2: lireTexte("  Nouveau prenom : ", client->prenom, TAILLE_PRENOM); break;
                case 3: saisirEmailUnique(b, client); break;
                case 4: lireChiffres("  Nouveau telephone (10 chiffres) : ", client->telephone, TAILLE_TELEPHONE, 10); break;
                case 5: saisirAdresse(&client->adresse); break;
                case 0: break;
            }
        } while (choix != 0);
    }
}
void supprimerClient(Boutique *b){
    int indice;
    int i;
    int commandeEnCours = 0;
    Client *client;

    afficherTitre("SUPPRIMER UN CLIENT");
    indice = choisirClient(b);
    if (indice != -1){
        client = &b->clients[indice];

        for (i = 0; i < client->nbCommandes; i++){
            if (commandeEstAnnulee(&client->commandes[i]) == 0){
                commandeEnCours = 1;
            }
        }

        if (commandeEnCours == 1){
            afficherErreur("Suppression refusee : ce client a des commandes non annulees.");
        }
        else{
            client->actif = 0;   /* suppression logique : le client reste en memoire */
            printf("  Client %d supprime.\n", client->idClient);
        }
    }
}
void afficherListeClients(Boutique *b){
    int i;
    int nbAffiches = 0;
    Client *client;

    afficherTitre("LISTE DES CLIENTS");
    printf("  ID\tNom\tPrenom\tEmail\tCommandes\tCA HT\tPoints\n");
    for (i = 0; i < b->nbClients; i++){
        client = &b->clients[i];
        if (client->actif == 1){
            printf("  %d\t%s\t%s\t%s\t%d\t%.2f\t%d\n",
                   client->idClient, client->nom, client->prenom, client->email,
                   client->nbCommandes, chiffreAffairesClient(client), client->pointsFidelite);
            nbAffiches++;
        }
    }
    if (nbAffiches == 0){
        printf("  Aucun client enregistre.\n");
    }
}
void afficherUnClient(Boutique *b){
    int indice;
    int i;
    int j;
    Client *client;
    Commande *commande;
    LigneCommande *ligne;

    afficherTitre("FICHE CLIENT");
    indice = choisirClient(b);
    if (indice != -1){
        client = &b->clients[indice];

        printf("  Numero    : %d\n", client->idClient);
        printf("  Nom       : %s %s\n", client->prenom, client->nom);
        printf("  Email     : %s\n", client->email);
        printf("  Telephone : %s\n", client->telephone);
        printf("  Adresse   : ");
        afficherAdresse(&client->adresse);
        printf("\n");
        printf("  Points de fidelite : %d\n", client->pointsFidelite);
        printf("  Chiffre d'affaires HT : %.2f EUR\n", chiffreAffairesClient(client));
        printf("\n  Historique des commandes (%d) :\n", client->nbCommandes);
        for (i = 0; i < client->nbCommandes; i++){
            commande = &client->commandes[i];
            printf("  - Commande %d du %d/%d/%d | %s | Total TTC : %.2f EUR\n",
                   commande->numero, commande->dateCommande.jour, commande->dateCommande.mois,
                   commande->dateCommande.annee, commande->statut, commande->montantTTC);
            for (j = 0; j < commande->nbLignes; j++){
                ligne = &commande->lignes[j];
                printf("      %s\t%s\tx%d\t%.2f EUR\n",
                       ligne->refProduit, ligne->designation, ligne->quantite, ligne->sousTotalHT);
            }
        }
    }
}
