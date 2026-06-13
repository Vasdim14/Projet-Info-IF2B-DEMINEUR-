#include "demineur.h"

void demarrer_partie(){
    Jeu partie;
    int mode, taille, diff;

    afficher_menu_mode();
    mode = saisir_entier(" Quel est votre choix : ", 1, 2);
    printf(" Les dimensions de la grille disponible sont %d a %d :\n", TAILLE_MIN, TAILLE_MAX);
    taille = saisir_entier(" Choisissez une taille N (grille NxN) : ", TAILLE_MIN, TAILLE_MAX);

    afficher_menu_difficulte();
    diff = saisir_entier(" Quel est votre choix : ", 1, 3);

    initialiser_jeu(&partie);
    partie.mode = mode;
    partie.taille = taille;
    partie.difficulte = diff;

    placer_mines(&partie);
    if (partie.mode == BONUS_MALUS){
        placer_bonus_malus(&partie);}
    calculer_voisins(&partie);

    tour_de_jeu(&partie);}

void reprendre_partie(){
    Jeu partie;
    if (!charger(&partie)){
        pause_entree();
        return;}
    pause_entree();
    tour_de_jeu(&partie);}

void poser_drapeau(Jeu *jeu, int ligne, int col){
    if (jeu->grille[ligne][col].visible == REVELE){
        printf(" Vous ne pouvez pas revelee cette case car elle l'est deja.\n");}
    else if (jeu->grille[ligne][col].visible == DRAPEAU){
        jeu->grille[ligne][col].visible = CACHE;
        printf(" Vous venez de retirer le drapeau.\n");}
    else {
        jeu->grille[ligne][col].visible = DRAPEAU;
        printf(" Vous venez de poser un drapeau.\n");}}

void terminer_partie(Jeu jeu, char message[]){
    jeu.tours_brouillage = 0;
    effacer_ecran();
    afficher_grille(jeu);
    printf("\n%s\n", message);
    afficher_score(jeu);
    pause_entree();}

void tour_de_jeu(Jeu *jeu){
    int fini = 0;
    int choix, ligne, col, contenu;

    while (!fini){
        effacer_ecran();
        afficher_grille(*jeu);

        if (jeu->tours_brouillage > 0){
            jeu->tours_brouillage--;}

        printf("\nChoisissez une options :\n");
        printf(" 1. Reveler une case.\n");
        printf(" 2. Placer ou retirer un drapeau.\n");
        printf(" 3. Sauvegarder la partie.\n");
        printf(" 4. Abandonner ou quitter la partie.\n");

        choix = saisir_entier(" Votre choix : ", 1, 4);

        if (choix == 3){
            sauvegarder(*jeu);
            pause_entree();
            continue;
        }
        if (choix == 4){
            terminer_partie(*jeu," Vous abandonnez la partie.");
            return;}

        if (choix == 2){
            printf("\nCase a marquer (de 1 a %d) :\n", jeu->taille);
            ligne = saisir_entier(" Ligne   : ", 1, jeu->taille) - 1;
            col = saisir_entier(" Colonne : ", 1, jeu->taille) - 1;
            poser_drapeau(jeu, ligne, col);
            pause_entree();
            continue;}

        printf("\nCase a reveler (de 1 a %d) :\n", jeu->taille);
        ligne = saisir_entier(" Ligne   : ", 1, jeu->taille) - 1;
        col = saisir_entier(" Colonne : ", 1, jeu->taille) - 1;

        if (jeu->grille[ligne][col].visible == REVELE){
            printf(" Cette case a deja ete revelee.\n");
            pause_entree();
            continue;}

        if (jeu->grille[ligne][col].visible == DRAPEAU){
            printf(" Cette case porte un drapeau : retirez-le d'abord.\n");
            pause_entree();
            continue;}

        contenu = jeu->grille[ligne][col].contenu;

        if (contenu == MINE){
            jeu->grille[ligne][col].visible = REVELE;
            if (jeu->mode == BONUS_MALUS && jeu->vies > 1){
                jeu->vies--;
                jeu->grille[ligne][col].contenu = 0;
                effacer_ecran();
                afficher_grille(*jeu);
                printf("\n Ouille! Vous etes tombe sur une mine. Il vous reste donc %d vies.\n", jeu->vies);
                pause_entree();
                continue;}

            terminer_partie(*jeu, " Ouille! Vous etes tombe sur une mine, vous avez donc perdu.");
            return;}

        if (contenu == BONUS){
            jeu->grille[ligne][col].visible = REVELE;
            jeu->vies++;
            printf("\n Bien joue, vous avez recuperer 1 vie en plus. Vous avez donc %d\n", jeu->vies);
            pause_entree();}

        else if (contenu == MALUS){
            jeu->grille[ligne][col].visible = REVELE;
            jeu->tours_brouillage = 2;
            printf("\n Attention! Vous etes tomber sur une case brouillage. Vous ne verrez pas la grille pendant 2 tours.\n");
            pause_entree();}

        else { reveler_propagation(jeu, ligne, col);}

        if (verifier_victoire(*jeu)){
            terminer_partie(*jeu, " FELICITATIONS ! Vous avez gagne ! ");
            return;}}}
