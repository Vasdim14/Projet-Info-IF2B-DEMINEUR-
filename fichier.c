#include "demineur.h"

int sauvegarde_existe(){
    FILE *f = fopen(FICHIER_SAUVE, "r");
    if (f == NULL){
        return 0;}
    fclose(f);
    return 1;}

int sauvegarder(Jeu jeu){
    FILE *f;
    int i, j;

    f = fopen(FICHIER_SAUVE, "w");
    if (f == NULL){
        printf(" ERREUR : impossible d'ouvrir le fichier.\n");
        return 0;}

    fprintf(f, "%d\n", jeu.mode);
    fprintf(f, "%d\n", jeu.taille);
    fprintf(f, "%d\n", jeu.difficulte);
    fprintf(f, "%d\n", jeu.nb_mines);
    fprintf(f, "%d\n", jeu.nb_bonus);
    fprintf(f, "%d\n", jeu.nb_malus);
    fprintf(f, "%d\n", jeu.vies);
    fprintf(f, "%d\n", jeu.tours_brouillage);

    for (i = 0; i < jeu.taille; i++){
        for (j = 0; j < jeu.taille; j++){
            fprintf(f, "%d\n", jeu.grille[i][j].contenu);
            fprintf(f, "%d\n", jeu.grille[i][j].visible);}}

    fclose(f);
    printf("\n Votre partie vient d'etre sauvegardee dans '%s'.\n", FICHIER_SAUVE);
    return 1;}

int charger(Jeu *jeu){
    FILE *f;
    int i, j;

    f = fopen(FICHIER_SAUVE, "r");

    if (f == NULL){
        printf(" Aucune sauvegarde n'a été trouve.\n");
        return 0;}

    fscanf(f, "%d", &jeu->mode);
    fscanf(f, "%d", &jeu->taille);
    fscanf(f, "%d", &jeu->difficulte);
    fscanf(f, "%d", &jeu->nb_mines);
    fscanf(f, "%d", &jeu->nb_bonus);
    fscanf(f, "%d", &jeu->nb_malus);
    fscanf(f, "%d", &jeu->vies);
    fscanf(f, "%d", &jeu->tours_brouillage);

    for (i = 0; i < jeu->taille; i++){
        for (j = 0; j < jeu->taille; j++){
            fscanf(f, "%d", &jeu->grille[i][j].contenu);
            fscanf(f, "%d", &jeu->grille[i][j].visible);}}

    fclose(f);
    jeu->debut = time(NULL);
    printf("\n La sauvegarde vient d'etre chargee.\n");
    return 1;}