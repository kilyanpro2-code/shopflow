cmake_minimum_required(VERSION 3.10)
project(ShopFlow C)

set(CMAKE_C_STANDARD 11)

add_executable(ShopFlow main.c produit.c initialisation.c utils.c client.c statistique.c commande.c)
