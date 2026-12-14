# ShopFlow

Application en ligne de commande, écrite en C, pour gérer une petite boutique en ligne : catalogue, clients, commandes et statistiques de vente.

Projet de groupe réalisé en 1re année à l'Efrei Paris (2026).

## Fonctionnalités

- **Produits** : ajout, modification, suppression, recherche et affichage du catalogue.
- **Clients** : ajout, modification, suppression, liste et fiche détaillée, avec adresse de livraison et points de fidélité.
- **Commandes** : création ligne par ligne, ajout et suppression de lignes, changement de statut, annulation avec remise en stock, codes promo (`BIENVENUE`, `FIDELE`, `VIP`) et historique des opérations. Le total tient compte de la remise, de la TVA et des frais de port.
- **Statistiques** : chiffre d'affaires global ou sur une période, palmarès des produits et des clients, alertes de stock.
- **Saisies contrôlées** : entiers bornés, dates (années bissextiles comprises), e-mails, téléphones et codes postaux. Une ligne trop longue est tronquée au lieu de déborder, et le programme se ferme proprement si l'entrée se termine.

Au lancement, le programme charge des données de démonstration : 8 produits, 5 clients et quelques commandes.

## Compiler et lancer

Avec CMake :

```bash
cmake -S . -B build
cmake --build build
./build/ShopFlow
```

Ou directement avec gcc :

```bash
gcc -std=c11 -Wall -Wextra *.c -o shopflow
./shopflow
```

## Organisation du code

| Fichier | Rôle |
| --- | --- |
| `main.c` | Menus et boucle principale |
| `produit.c`, `produit.h` | Catalogue et stock |
| `client.c`, `client.h` | Clients et points de fidélité |
| `commande.c`, `commande.h` | Commandes, codes promo et historique |
| `statistique.c`, `statistique.h` | Chiffre d'affaires et palmarès |
| `utils.c`, `utils.h` | Saisies contrôlées et affichage |
| `initialisation.c`, `initialisation.h` | Données de démonstration et libération de la mémoire |
| `types.h` | Structures partagées |

## Auteurs

- Kilyan Bordin
- Do Phat
- Guillaume Li
