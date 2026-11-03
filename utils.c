/* utils.c - Implementation du module "Saisie & validation" */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "utils.h"

/* ====================== Saisie securisee ====================== */

void lireLigne(char *buffer, int taille)
{
    int longueur;
    char reste[TAILLE_BUFFER];
    bool fini = false;
    bool ligneComplete = false;

    buffer[0] = '\0';
    if (fgets(buffer, taille, stdin) != NULL)
    {
        longueur = strlen(buffer);
        if (longueur > 0)
        {
            if (buffer[longueur - 1] == '\n')
            {
                buffer[longueur - 1] = '\0';
                ligneComplete = true;
            }
        }
        if (!ligneComplete)
        {
            /* Ligne trop longue : on jette le reste jusqu'au '\n' */
            while (!fini)
            {
                if (fgets(reste, sizeof(reste), stdin) == NULL)
                {
                    fini = true;
                }
                else if (reste[strlen(reste) - 1] == '\n')
                {
                    fini = true;
                }
            }
        }
    }
}

void saisirChaine(char *dest, int tailleMax, char *message)
{
    char tampon[TAILLE_BUFFER];
    int longueur;
    bool valide;

    do
    {
        valide = false;
        printf("%s", message);
        lireLigne(tampon, TAILLE_BUFFER);
        longueur = strlen(tampon);
        if (longueur == 0)
        {
            afficherErreur("Le champ ne peut pas etre vide.");
        }
        else if (longueur >= tailleMax)
        {
            printf("[ERREUR] %d caracteres maximum.\n", tailleMax - 1);
        }
        else
        {
            valide = true;
        }
    } while (!valide);

    strcpy(dest, tampon);
}

int saisirEntier(char *message, int min, int max)
{
    char tampon[TAILLE_BUFFER];
    int i, debut, nbChiffres, valeur;
    bool valide;

    do
    {
        valide = false;
        valeur = 0;
        printf("%s", message);
        lireLigne(tampon, TAILLE_BUFFER);

        debut = 0;
        if (tampon[0] == '-')
        {
            debut = 1;
        }
        nbChiffres = strlen(tampon) - debut;

        if (nbChiffres >= 1 && nbChiffres <= 9)
        {
            valide = true;
            for (i = debut; tampon[i] != '\0'; i++)
            {
                if (tampon[i] < '0' || tampon[i] > '9')
                {
                    valide = false;
                }
                else
                {
                    valeur = valeur * 10 + (tampon[i] - '0');
                }
            }
            if (debut == 1)
            {
                valeur = -valeur;
            }
        }

        if (valide && (valeur < min || valeur > max))
        {
            valide = false;
        }
        if (!valide)
        {
            printf("[ERREUR] Entrez un entier entre %d et %d.\n", min, max);
        }
    } while (!valide);

    return valeur;
}

float saisirReel(char *message, float min, float max)
{
    char tampon[TAILLE_BUFFER];
    int i, nbChiffres, nbSeparateurs;
    double valeur, diviseur;
    float resultat = 0;
    bool valide;

    do
    {
        valide = true;
        valeur = 0;
        diviseur = 1;
        nbChiffres = 0;
        nbSeparateurs = 0;
        printf("%s", message);
        lireLigne(tampon, TAILLE_BUFFER);

        for (i = 0; tampon[i] != '\0'; i++)
        {
            if (tampon[i] >= '0' && tampon[i] <= '9')
            {
                nbChiffres++;
                valeur = valeur * 10 + (tampon[i] - '0');
                if (nbSeparateurs == 1)
                {
                    diviseur = diviseur * 10;
                }
            }
            else if (tampon[i] == '.' || tampon[i] == ',')
            {
                nbSeparateurs++;
            }
            else
            {
                valide = false;
            }
        }

        if (nbChiffres < 1 || nbChiffres > 12 || nbSeparateurs > 1)
        {
            valide = false;
        }

        if (valide)
        {
            resultat = (float)(valeur / diviseur);
            if (resultat < min || resultat > max)
            {
                valide = false;
            }
        }
        if (!valide)
        {
            printf("[ERREUR] Entrez un nombre entre %.2f et %.2f.\n", min, max);
        }
    } while (!valide);

    return resultat;
}

bool saisirOuiNon(char *message)
{
    char tampon[TAILLE_BUFFER];
    bool reponse = false;
    bool valide;

    do
    {
        valide = false;
        printf("%s (o/n) : ", message);
        lireLigne(tampon, TAILLE_BUFFER);
        if (strlen(tampon) == 1)
        {
            if (tampon[0] == 'o' || tampon[0] == 'O')
            {
                reponse = true;
                valide = true;
            }
            else if (tampon[0] == 'n' || tampon[0] == 'N')
            {
                reponse = false;
                valide = true;
            }
        }
        if (!valide)
        {
            afficherErreur("Repondez par o ou n.");
        }
    } while (!valide);

    return reponse;
}

void attendreEntree()
{
    char tampon[TAILLE_BUFFER];

    printf("Appuyez sur Entree pour continuer...");
    lireLigne(tampon, TAILLE_BUFFER);
}

/* ========================= Validation ========================= */

bool estBissextile(int annee)
{
    bool resultat;

    if ((annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0))
    {
        resultat = true;
    }
    else
    {
        resultat = false;
    }
    return resultat;
}

int nbJoursDansMois(int mois, int annee)
{
    int resultat;

    if (mois == 4 || mois == 6 || mois == 9 || mois == 11)
    {
        resultat = 30;
    }
    else if (mois == 2)
    {
        if (estBissextile(annee))
        {
            resultat = 29;
        }
        else
        {
            resultat = 28;
        }
    }
    else if (mois >= 1 && mois <= 12)
    {
        resultat = 31;
    }
    else
    {
        resultat = 0;
    }
    return resultat;
}

bool validerDate(int jour, int mois, int annee)
{
    bool resultat = false;

    if (annee >= ANNEE_MIN && annee <= ANNEE_MAX && mois >= 1 && mois <= 12)
    {
        if (jour >= 1 && jour <= nbJoursDansMois(mois, annee))
        {
            resultat = true;
        }
    }
    return resultat;
}

bool estNumerique(char *chaine, int longueurAttendue)
{
    int i;
    int longueur = strlen(chaine);
    bool resultat = true;

    if (longueur != longueurAttendue)
    {
        resultat = false;
    }
    for (i = 0; i < longueur; i++)
    {
        if (chaine[i] < '0' || chaine[i] > '9')
        {
            resultat = false;
        }
    }
    return resultat;
}

bool validerEmail(char *email)
{
    int i;
    int longueur = strlen(email);
    int nbArobase = 0;
    int posArobase = -1;
    bool resultat;

    for (i = 0; i < longueur; i++)
    {
        if (email[i] == '@')
        {
            nbArobase++;
            posArobase = i;
        }
    }
    if (nbArobase == 1 && posArobase > 0 && posArobase < longueur - 1)
    {
        resultat = true;
    }
    else
    {
        resultat = false;
    }
    return resultat;
}

/* ================= Saisies de champs structures ================ */

void saisirDate(Date *d, char *message)
{
    bool valide;

    printf("%s\n", message);
    do
    {
        d->jour  = saisirEntier("  Jour  : ", 1, 31);
        d->mois  = saisirEntier("  Mois  : ", 1, 12);
        d->annee = saisirEntier("  Annee : ", ANNEE_MIN, ANNEE_MAX);
        valide = validerDate(d->jour, d->mois, d->annee);
        if (!valide)
        {
            afficherErreur("Cette date n'existe pas, recommencez.");
        }
    } while (!valide);
}

void saisirEmail(char *dest, int tailleMax)
{
    char tampon[TAILLE_BUFFER];
    bool valide;

    do
    {
        saisirChaine(tampon, tailleMax, "Email : ");
        valide = validerEmail(tampon);
        if (!valide)
        {
            afficherErreur("Email invalide (un seul '@', avec du texte autour).");
        }
    } while (!valide);

    strcpy(dest, tampon);
}

void saisirTelephone(char *dest)
{
    char tampon[TAILLE_BUFFER];
    bool valide;

    do
    {
        printf("Telephone (%d chiffres) : ", LONGUEUR_TELEPHONE);
        lireLigne(tampon, TAILLE_BUFFER);
        valide = estNumerique(tampon, LONGUEUR_TELEPHONE);
        if (!valide)
        {
            printf("[ERREUR] Il faut exactement %d chiffres.\n", LONGUEUR_TELEPHONE);
        }
    } while (!valide);

    strcpy(dest, tampon);
}

void saisirCodePostal(char *dest)
{
    char tampon[TAILLE_BUFFER];
    bool valide;

    do
    {
        printf("Code postal (%d chiffres) : ", LONGUEUR_CODE_POSTAL);
        lireLigne(tampon, TAILLE_BUFFER);
        valide = estNumerique(tampon, LONGUEUR_CODE_POSTAL);
        if (!valide)
        {
            printf("[ERREUR] Il faut exactement %d chiffres.\n", LONGUEUR_CODE_POSTAL);
        }
    } while (!valide);

    strcpy(dest, tampon);
}

void saisirAdresse(Adresse *a)
{
    saisirChaine(a->rue, TAILLE_RUE, "Rue : ");
    saisirChaine(a->ville, TAILLE_VILLE, "Ville : ");
    saisirCodePostal(a->codePostal);
    saisirChaine(a->pays, TAILLE_PAYS, "Pays : ");
}

/* ===================== Outils de recherche ==================== */

char enMinuscule(char c)
{
    char resultat = c;

    if (c >= 'A' && c <= 'Z')
    {
        resultat = (char)(c - 'A' + 'a');
    }
    return resultat;
}

bool contientMotCle(char *texte, char *motCle)
{
    int i, j;
    int longTexte = strlen(texte);
    int longMot = strlen(motCle);
    bool trouve = false;

    for (i = 0; i + longMot <= longTexte && !trouve; i++)
    {
        j = 0;
        while (j < longMot && enMinuscule(texte[i + j]) == enMinuscule(motCle[j]))
        {
            j++;
        }
        if (j == longMot)
        {
            trouve = true;
        }
    }
    return trouve;
}

/* ====================== Affichage formate ===================== */

void afficherSeparateur(char symbole)
{
    int i;

    for (i = 0; i < LARGEUR_LIGNE; i++)
    {
        printf("%c", symbole);
    }
    printf("\n");
}

void afficherEspaces(int nb)
{
    int i;

    for (i = 0; i < nb; i++)
    {
        printf(" ");
    }
}

void afficherTitre(char *titre)
{
    afficherSeparateur('=');
    printf("  %s\n", titre);
    afficherSeparateur('=');
}

void afficherDate(Date *d)
{
    printf("%d/%d/%d", d->jour, d->mois, d->annee);
}

void afficherAdresse(Adresse *a)
{
    printf("%s, %s %s, %s", a->rue, a->codePostal, a->ville, a->pays);
}

void afficherMontant(float montant)
{
    printf("%.2f EUR", montant);
}

void afficherErreur(char *message)
{
    printf("[ERREUR] %s\n", message);
}

void afficherSucces(char *message)
{
    printf("[OK] %s\n", message);
}