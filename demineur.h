#ifndef DEMINEUR
#define DEMINEUR

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAILLE_MIN 6
#define TAILLE_MAX 12
#define FICHIER_SAUVE "sauvegarde.dat"

enum { VIDE = 0, MINE = -1, BONUS = -2, MALUS = -3 };
enum { CACHE = 0, REVELE = 1, DRAPEAU = 2 };
enum { CLASSIQUE = 1, BONUS_MALUS = 2 };
enum { FACILE = 1, MOYEN = 2, DIFFICILE = 3 };

typedef struct {
    int contenu;
    int visible;
} Case;

typedef struct {
    Case grille[TAILLE_MAX][TAILLE_MAX];
    int taille;
    int mode;
    int difficulte;
    int nb_mines;
    int nb_bonus;
    int nb_malus;
    int vies;
    int tours_brouillage;
    time_t debut;
} Jeu;

// grille.c
void initialiser_jeu(Jeu *jeu);
void placer_mines(Jeu *jeu);
void placer_bonus_malus(Jeu *jeu);
int compter_mines_voisines(Jeu *jeu, int ligne, int col);
void calculer_voisins(Jeu *jeu);
void reveler_propagation(Jeu *jeu, int ligne, int col);
int verifier_victoire(Jeu jeu);

// affichage.c
void afficher_grille(Jeu jeu);
void afficher_menu_principal();
void afficher_menu_mode();
void afficher_menu_difficulte();
void afficher_score(Jeu jeu);
void effacer_ecran();

// saisie.c
int saisir_entier(char message[], int min, int max);
void pause_entree();


// fichier.c
int sauvegarder(Jeu jeu);
int charger(Jeu *jeu);
int sauvegarde_existe();

// jeu.c
void demarrer_partie();
void reprendre_partie();
void tour_de_jeu(Jeu *jeu);
void poser_drapeau(Jeu *jeu, int ligne, int col);
void terminer_partie(Jeu jeu, char message[]);

#endif
