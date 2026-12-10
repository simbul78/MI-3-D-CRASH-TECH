#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
typedef struct victime{
    int location;
    int type_utilisateur;
    int genre;
    int année_naissance;
    int gravité;
    struct victime * vicsuivant;
}victime;
typedef victime  * pvictime;
typedef struct voiture{
    int vehicleid;
    int raison_accident;
    pvictime v;
    struct voiture *  voituresuivant; 
}voiture;
typedef voiture  * pvoiture;
typedef struct crash{
    char clé;
    int année;
    int collisionid;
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
pvictime creationvictime(int age,int genre,int gravité, int type_utilisateur);
pvoiture creationvoiture(int el,int raison_accident,pvictime v);
