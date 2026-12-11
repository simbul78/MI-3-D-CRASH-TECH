#ifndef CRASH_H
#define CRASH_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
typedef struct victime{
    int emplacement;
    int type_utilisateur;
    int gravite;
    int genre;
    int annee_naissance;
    struct victime * vicsuivant;
}victime;
typedef victime  * pvictime;
typedef struct voiture{
    int id_voiture;
    int raison_accident;
    pvictime v;
    struct voiture *  voituresuivant; 
}voiture;
typedef voiture  * pvoiture;
typedef struct crash{
    char cle[64];
    int annee;
    int id_collision;
    pvoiture voiture;
    struct crash *fg;
    struct crash *fd;
    int equilibre;
}crash;
typedef crash *pcrash;
int min(int a, int b);
int max(int a, int b);
int existeFilsGauche(pcrash a);
int existeFilsDroit(pcrash a);
pvictime creationvictime(int emplacement,int type_utilisateur,int gravite,int genre,int annee_naissance );
pvoiture creationvoiture(int id_voiture,int raison_accident,pvictime v);
pcrash creationcrash(int annee,int id_collision, pvoiture voiture);
void ajouter_victime(pvoiture voiture, pvictime nouvelle_victime);
void ajouter_voiture(pcrash accident, pvoiture nouvelle_voiture);
pcrash rotationDroite(pcrash a);
pcrash rotationGauche(pcrash a);
pcrash doubleRotationGauche(pcrash a);
pcrash doubleRotationDroite(pcrash a);
pcrash equilibrageAVL(pcrash a);
pcrash insertion(pcrash A,int annee,int id_collision,pvoiture voiture, int *h);
pcrash recherche_crash(pcrash racine, char* cle);
pvoiture recherche_voiture(pvoiture voiture, int id_voiture);
pvictime recherche_victime(pvictime v,int emplacement,int type_utilisateur, int genre, int gravite,int annee_naissance);
pcrash lire_csv_crash(const char *chemin_fichier, pcrash racine);
void liberer_victimes(pvictime v);
void liberer_voiture(pvoiture voiture);
void liberer_crash(pcrash crash);
void affichage_crash(pcrash crash_recherche);
void demande_utilisateurs(pcrash a);
int crashData(const char *chemin_fichier);
#endif