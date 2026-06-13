#include "demineur.h"

int main(){
    int choix, quitter = 0;
    srand(time(0));

    while (!quitter){
        effacer_ecran();
        afficher_menu_principal();
        choix = saisir_entier(" Quel est votre choix : ", 1, 3);

        if (choix == 1){
            demarrer_partie();}

        else if (choix == 2){
            if (sauvegarde_existe()){
                reprendre_partie();}

            else {
                printf("\n Vous n'avez aucune sauvegarde disponible.\n");
                pause_entree();}}

        else {
            quitter = 1;}}}