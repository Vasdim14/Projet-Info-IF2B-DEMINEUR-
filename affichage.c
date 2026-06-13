#include "demineur.h"

void effacer_ecran(){
    printf("\n ==============================================================\n");}

void afficher_menu_principal() {
    printf("\n");
    printf(" =========================================\n");
    printf(" ||           D E M I N E U R           ||\n");
    printf(" =========================================\n");
    printf("\n");
    printf(" 1. Demarrer une nouvelle partie.\n");
    printf(" 2. Reprendre une partie sauvegardee.\n");
    printf(" 3. Quitter la partie.\n");}

void afficher_menu_mode(){
    printf(" Mode de jeu :\n");
    printf(" 1. Mode de jeu classique.\n");
    printf(" 2. Mode de jeu special (Bonus/Malus).\n");}

void afficher_menu_difficulte(){
    printf(" Difficultes :\n");
    printf(" 1. Facile avec 20%% de mines sur la grille.\n");
    printf(" 2. Moyen avec 25%% de mines sur la grille.\n");
    printf(" 3. Difficile avec 30%% de mines sur la grille.\n");}

void afficher_grille(Jeu jeu) {
    int i, j, nb_drapeaux = 0;
    int masque = jeu.tours_brouillage > 0;

    printf("      ");
    for (j = 0; j < jeu.taille; j++){
        printf(" %2d ", j + 1);}
    printf("\n");

    printf("     |");
    for (j = 0; j < jeu.taille; j++){
        printf("----");}
    printf("|\n");

    for (i = 0; i < jeu.taille; i++){
        printf(" %2d  |", i + 1);

        for (j = 0; j < jeu.taille; j++) {
            if (jeu.grille[i][j].visible == DRAPEAU){ nb_drapeaux++;}
            if (masque){ printf("  ? ");}
            else if (jeu.grille[i][j].visible == CACHE){ printf("  . ");}
            else if (jeu.grille[i][j].visible == DRAPEAU){ printf("  P ");}
            else {
                if (jeu.grille[i][j].contenu == MINE){ printf("  X ");}
                else if (jeu.grille[i][j].contenu == BONUS){ printf("  B ");}
                else if (jeu.grille[i][j].contenu == MALUS){ printf("  M ");}
                else if (jeu.grille[i][j].contenu == 0){ printf("    ");}
                else { printf("  %d ", jeu.grille[i][j].contenu);}}}
        printf("|\n");}

    printf("     |");
    for (j = 0; j < jeu.taille; j++){
        printf("----");}
    printf("|\n");

    printf(" Mines restantes : %d", jeu.nb_mines - nb_drapeaux);
    if (jeu.mode == BONUS_MALUS){
        printf(" |  Vies : %d", jeu.vies);
        if (jeu.tours_brouillage > 0)
            printf(" |  Brouillage : %d tours", jeu.tours_brouillage);}

    printf("\n Legende : ( . = cachee ) ( P = drapeau ) ( X = mine )");
    if (jeu.mode == BONUS_MALUS){
        printf(" ( B = bonus ) ( M = malus )");}
    printf("\n");}

void afficher_score(Jeu jeu){
    long sec = time(NULL) - jeu.debut;
    printf("\n Le temps de jeu ete de %ld minutes et %02ld secondes.\n", sec / 60, sec % 60);}