//
// Created by Phat on 31/10/2026.
//
/* - Saisie et verification des donnees - */
#include "utils.h"
#include <stdlib.h>
/* - Affichage - */
void afficherTitre(char titre[]){
    printf("\n===== %s =====\n", titre);
}
void afficherErreur(char message[]){
    printf("  [!] %s\n", message);
}
void afficherSucces(char message[]){
    printf("  [OK] %s\n", message);
}
/* - Verification - */
int contientQueDesChiffres(char texte[]){
    int i;
    int longueur;
    longueur = strlen(texte);
    if (longueur == 0){
        return 0;
    }
    for (i = 0; i < longueur; i++){
        if (texte[i] < '0' || texte[i] > '9'){
            return 0;
        }
    }
    return 1;
}
int validerEmail(char email[]){
    int i;
    int longueur;
    int position = -1;
    longueur = strlen(email);
    for (i = 0; i < longueur; i++)
    {
        if (email[i] == '@')
        {
            position = i;
        }
    }
    if (position > 0 && position < longueur - 1){
        return 1;
    }
    return 0;
}
int validerChiffres(char texte[], int nombre)
{
    int longueur;
    longueur = strlen(texte);
    if (longueur == nombre && contientQueDesChiffres(texte) == 1){
        return 1;
    }
    return 0;
}
int contientMotCle(char texte[], char motCle[]){
    return strstr(texte, motCle) != NULL;
}
/* - Saisie - */
void lireLigne(char ligne[], int taille)
{
    if (fgets(ligne, taille, stdin) == NULL){
        ligne[0] = '\0';
    }
    ligne[strcspn(ligne, "\n")] = '\0';
}
int lireEntier(char message[]){
    char ligne[200];
    int valeur = 0;
    int i;
    int longueur;
    int valide = 0;

    while (valide == 0){
        printf("%s", message);
        lireLigne(ligne, sizeof(ligne));
        longueur = strlen(ligne);
        if (longueur >= 1 && longueur <= 9 && contientQueDesChiffres(ligne) == 1){
            valeur = 0;
            for (i = 0; i < longueur; i++)
            {
                valeur = valeur * 10 + (ligne[i] - '0');
            }
            valide = 1;
        }
        else{
            afficherErreur("Veuillez saisir un nombre entier positif (9 chiffres maximum).");
        }
    }
    return valeur;
}
int lireEntierBorne(char message[], int min, int max){
    int valeur;
    do{
        valeur = lireEntier(message);
        if (valeur < min || valeur > max){
            printf("  [!] Le nombre doit etre entre %d et %d.\n", min, max);
        }
    } while (valeur < min || valeur > max);
    return valeur;
}
void lireTexte(char message[], char destination[], int tailleMax){
    char ligne[200];
    int longueur;
    int valide = 0;
    while (valide == 0){
        printf("%s", message);
        lireLigne(ligne, sizeof(ligne));
        longueur = strlen(ligne);
        if (longueur == 0){
            afficherErreur("Ce champ ne peut pas etre vide.");
        }
        else if (longueur >= tailleMax)   /* il faut aussi une case pour le '\0' */{
            printf("  [!] Texte trop long (%d caracteres maximum).\n", tailleMax - 1);
        }
        else{
            strcpy(destination, ligne);
            valide = 1;
        }
    }
}
void lireEmail(char message[], char destination[], int tailleMax){
    int valide;
    do{
        lireTexte(message, destination, tailleMax);
        valide = validerEmail(destination);
        if (valide == 0)
        {
            afficherErreur("Email invalide (exemple : julie@mail.fr).");
        }
    } while (valide == 0);
}
void lireChiffres(char message[], char destination[], int tailleMax, int nombre){
    int valide;
    do{
        lireTexte(message, destination, tailleMax);
        valide = validerChiffres(destination, nombre);
        if (valide == 0)
        {
            printf("  [!] Il faut exactement %d chiffres.\n", nombre);
        }
    } while (valide == 0);
}
int saisirEntier(char message[], int min, int max){
    return lireEntierBorne(message, min, max);
}
void saisirChaine(char destination[], int taille, char message[]){
    lireTexte(message, destination, taille);
}
float saisirReel(char message[], float min, float max){
    char ligne[200];
    char *fin;
    float valeur;
    while (1){
        printf("%s", message);
        lireLigne(ligne, sizeof(ligne));
        valeur = (float) strtod(ligne, &fin);
        if (fin != ligne && *fin == '\0' && valeur >= min && valeur <= max){
            return valeur;
        }
        printf("  [!] Saisissez un nombre entre %.2f et %.2f.\n", min, max);
    }
}