cmake_minimum_required(VERSION 4.2)
project(untitled5 C)

set(CMAKE_C_STANDARD 11)

add_executable(untitled5 main.c
        demineur.h
        affichage.c
        jeu.c
        grille.c
        saisie.c
        fichier.c)
