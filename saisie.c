#include "demineur.h"

int saisir_entier(char message[], int min, int max){
    int c,n, lu, ok = 0;
    do {
        printf("%s", message);
        lu = scanf("%d", &n);
        while ((c = getchar()) != '\n' && c != EOF);
        if (lu == 1 && n >= min && n <= max){
            ok = 1;}
        else {
            printf(" Vous n'avez pas saisie une valeur disponible. Veuillez entrer un entier entre %d et %d.\n", min, max);}}
    while (!ok);
    return n;}

void pause_entree() {
    printf(" Appuyez sur la touche ENTREE pour continuer...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);}
