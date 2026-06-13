#include "demineur.h"

void initialiser_jeu(Jeu *jeu){
    int i, j;
    for (i = 0; i < TAILLE_MAX; i++){
        for (j = 0; j < TAILLE_MAX; j++){
            jeu->grille[i][j].contenu = VIDE;
            jeu->grille[i][j].visible = CACHE;}}
    jeu->vies = 1;
    jeu->tours_brouillage = 0;
    jeu->debut = time(NULL);}

void placer_mines(Jeu *jeu){
    double taux;
    int nb, pose, lig, col;

    if (jeu->difficulte == MOYEN){ taux = 0.25;}
    else if (jeu->difficulte == DIFFICILE){ taux = 0.30;}
    else { taux = 0.20;}

    nb = (int)(taux * jeu->taille * jeu->taille);
    jeu->nb_mines = nb;

    pose = 0;
    while (pose < nb){
        lig = rand() % jeu->taille;
        col = rand() % jeu->taille;
        if (jeu->grille[lig][col].contenu == VIDE){
            jeu->grille[lig][col].contenu = MINE;
            pose++;}}}

void placer_bonus_malus(Jeu *jeu){
    int nb, pose, lig, col;

    nb = (int)(0.5 * jeu->taille);
    jeu->nb_bonus = nb;
    jeu->nb_malus = nb;

    pose = 0;
    while (pose < nb){
        lig = rand() % jeu->taille;
        col = rand() % jeu->taille;
        if (jeu->grille[lig][col].contenu == VIDE){
            jeu->grille[lig][col].contenu = BONUS;
            pose++;}}

    pose = 0;
    while (pose < nb){
        lig = rand() % jeu->taille;
        col = rand() % jeu->taille;
        if (jeu->grille[lig][col].contenu == VIDE){
            jeu->grille[lig][col].contenu = MALUS;
            pose++;}}}

int compter_mines_voisines(Jeu *jeu, int ligne, int col){
    int nb = 0;
    int di, dj, vl, vc;

    for (di = -1; di <= 1; di++){
        for (dj = -1; dj <= 1; dj++){
            if (di == 0 && dj == 0){
                continue;}
            vl = ligne + di;
            vc = col + dj;
            if (vl >= 0 && vl < jeu->taille && vc >= 0 && vc < jeu->taille){
                if (jeu->grille[vl][vc].contenu == MINE){
                    nb++;}}}}
    return nb;}

void calculer_voisins(Jeu *jeu){
    int i, j;
    for (i = 0; i < jeu->taille; i++){
        for (j = 0; j < jeu->taille; j++){
            if (jeu->grille[i][j].contenu == VIDE)
                jeu->grille[i][j].contenu = compter_mines_voisines(jeu, i, j);}}}

void reveler_propagation(Jeu *jeu, int ligne, int col){
    int pile_lig[TAILLE_MAX * TAILLE_MAX];
    int pile_col[TAILLE_MAX * TAILLE_MAX];
    int sommet = 0;
    int l, c, di, dj, vl, vc;

    jeu->grille[ligne][col].visible = REVELE;
    pile_lig[sommet] = ligne;
    pile_col[sommet] = col;
    sommet++;

    while (sommet > 0) {
        sommet--;
        l = pile_lig[sommet];
        c = pile_col[sommet];

        if (jeu->grille[l][c].contenu > 0){
            continue;}

        for (di = -1; di <= 1; di++){
            for (dj = -1; dj <= 1; dj++){
                if (di == 0 && dj == 0){
                    continue;}

                vl = l + di;
                vc = c + dj;

                if (vl < 0 || vl >= jeu->taille || vc < 0 || vc >= jeu->taille) {
                    continue;}

                if (jeu->grille[vl][vc].visible == CACHE){
                    int cont = jeu->grille[vl][vc].contenu;

                    if (cont == BONUS || cont == MALUS){
                        jeu->grille[vl][vc].visible = REVELE;}

                    else if (cont >= 0){
                        jeu->grille[vl][vc].visible = REVELE;
                        pile_lig[sommet] = vl;
                        pile_col[sommet] = vc;
                        sommet++;}}}}}}

int verifier_victoire(Jeu jeu){
    int i, j;
    for (i = 0; i < jeu.taille; i++){
        for (j = 0; j < jeu.taille; j++){
            if (jeu.grille[i][j].contenu != MINE && jeu.grille[i][j].visible != REVELE){
                return 0;}}}
    return 1;}