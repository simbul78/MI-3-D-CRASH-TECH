#ifndef ANNEE_DATA_H
#define ANNEE_DATA_H

#include <stdio.h>
#include <stdlib.h>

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

typedef struct {
    int annee;
    int id_accident;
} accident;

void initialiserTableau(stat_annee statistiques[]);
void afficheTableau(stat_annee statistiques[]);
void LireCsv(stat_annee statistiques[], char chemin[]);
void afficherStatistiquesAnnee(stat_annee statistiques[], int annee);
void viderBuffer(void);
void menuYearData(stat_annee statistiques[]);
void afficherMeilleurePireAnnee(stat_annee statistiques[]);
int yearData(char chemin[]);

int comparerAccidents(const void *a, const void *b);

#endif
