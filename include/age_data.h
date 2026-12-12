#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdio.h>
#include <stdlib.h>

// Structure d'un chainon de la liste (1 chainon = 1 age)
typedef struct Chainon {
    int age;
    int nb[2][3]; // genre : 0=homme, 1=femme / role : 0=conducteur, 1=passager, 2=pieton
    struct Chainon* suivant;
} Chainon;

typedef Chainon* PChainon;

// Cree et initialise un nouveau chainon pour un age donne
PChainon creerChainon(int age);

// Lit le fichier CSV et remplit la liste chainee triee par age
PChainon chargerChainon(PChainon tete, FILE* f);

// Cherche un age dans la liste (met *n a 1 si trouve, 0 sinon)
PChainon rechercherChainon(PChainon tete, int age, int* n);

// Calcule le pourcentage d'une partie par rapport au total
float pourcentage(int partie, int total);

// Renvoie le nombre de personnes d'un chainon selon les filtres choisis
int effectif(PChainon p, int filtre1, int filtre2);

// Affiche les pourcentages et la pyramide des ages dans le terminal
void afficherChainon(PChainon tete, int filtre1, int filtre2);

// Gere le menu interactif du mode AGE_DATA
void menuAgeData(PChainon tete);

// Libere toute la memoire allouee pour la liste chainee
void libererListe(PChainon tete);

// Fonction principale du module appelee depuis le main
int ageData(char nomFichier[]);

//bonus
// Affiche les statistiques regroupees par tranches d'age
void afficherTranchesAge(PChainon tete, int filtre1, int filtre2);

#endif
