
#ifndef INCLUDE_H
#define INCLUDE_H



#include <stdio.h>
#include <stdlib.h>
#include <string.h>



#define NB_ANNEE 20
#define ANNEE_DEBUT 2005



typedef struct {
    int annee;
    int nbaccidents;
    int nbindemnes;
    int nbmorts;
    int nbblesses_graves;
    int nbblesses_leger;
} stat_annee;




void initialiserTableau(stat_annee statistiques[]);
void afficheTableau(stat_annee statistiques[]);
void LireCsv(stat_annee statistiques[], char chemin[]);
void afficherStatistiquesAnnee(stat_annee statistiques[], int annee);
void menuYearData(stat_annee statistiques[]);

#endif
