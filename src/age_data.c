#include "age_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>





// Cree un nouveau chainon pour un age et met tous ses compteurs a 0
PChainon creerChainon(int age) {
    PChainon nouv = malloc(sizeof(Chainon));
    if (nouv == NULL) {
        printf("Erreur : impossible d'allouer la memoire pour un chainon.\n");
        exit(1);
    }

    nouv->age = age;
    nouv->suivant = NULL;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            nouv->nb[i][j] = 0;
        }
    }

    return nouv;
}








// Cherche un age dans la liste triee.
// Si trouve : *n = 1 et renvoie le chainon trouve.
// Sinon : *n = 0 et renvoie le chainon precedent (ou NULL s'il faut inserer en tete).
PChainon rechercherChainon(PChainon tete, int age, int* n) {
    PChainon p = tete;
    *n = 0;

    if (tete == NULL || age < tete->age) {
        return NULL;
    }

    while (p != NULL) {
        if (p->age == age) {
            *n = 1;
            return p;
        }
        if (p->suivant == NULL || p->suivant->age > age) {
            return p;
        }
        p = p->suivant;
    }

    return NULL;
}








// Lit le fichier CSV ligne par ligne et remplit la liste chainee par age croissant
PChainon chargerChainon(PChainon tete, FILE* f){

    int annee;
    int role;
    int genre;
    int naissance;
    int tmp2;
    int n;
    int lecture;
    char ligne[256];

    // Ignorer la ligne des titres
    if(fgets(ligne, sizeof(ligne), f) == NULL){
        printf("Erreur : fichier vide ou illisible\n");
        exit(1);
    }

    while((lecture = fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
          &annee, &tmp2, &tmp2, &tmp2, &role,
          &tmp2, &genre, &naissance, &tmp2)) == 9){

        // Verification des donnees
        if((genre == 1 || genre == 2) &&
           (role >= 1 && role <= 3) &&
           (annee >= 2005 && annee <= 2024) &&
           (naissance > 0 && naissance <= annee) &&
           (annee - naissance <= 130)){

            int age = annee - naissance;

            PChainon p = rechercherChainon(tete, age, &n);

            if(n == 0){

                PChainon nouv = creerChainon(age);

                if(p == NULL){
                    nouv->suivant = tete;
                    tete = nouv;
                }
                else{
                    nouv->suivant = p->suivant;
                    p->suivant = nouv;
                }

                p = nouv;
            }

            p->nb[genre - 1][role - 1]++;
        }
    }

    if(lecture != EOF || ferror(f)){
        printf("Erreur de lecture du fichier CSV\n");
        exit(1);
    }

    return tete;
}








// Calcule un pourcentage simple
float pourcentage(int partie, int total) {
    if (total == 0) {
        return 0.0f;
    }
    return ((float)partie / total) * 100.0f;
}







// Calcule le nombre de personnes d'un chainon selon les filtres choisis (0 = pas de filtre)
// filtre1 = genre et filtre2 = type d'usager
int effectif(PChainon p, int filtre1, int filtre2) {
    if (p == NULL) {
        return 0;
    }

    int nb = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            if ((filtre1 == 0 || i == filtre1 - 1) && (filtre2 == 0 || j == filtre2 - 1)) {
                nb += p->nb[i][j];
            }
        }
    }
    return nb;
}







// Affiche la pyramide des ages de maniere compacte et lisible
void afficherChainon(PChainon tete, int filtre1, int filtre2) {
    PChainon p = tete;
    int total = 0;

    // 1er passage : calcul du total correspondant aux filtres
    while (p != NULL) {
        total += effectif(p, filtre1, filtre2);
        p = p->suivant;
    }

    if (total == 0) {
        printf("Aucune personne correspondante.\n");
        return;
    }

    // 2e passage : affichage uniquement des ages presents (pourcent > 0)
    p = tete;
    while (p != NULL) {
        int nombre = effectif(p, filtre1, filtre2);
        float pourcent = pourcentage(nombre, total);

        if (nombre > 0) {
            printf("%3d ans : %6.2f %% (%3d) | ", p->age, pourcent, nombre);

            // 1 caractere '#' pour environ 2% (max 50 caracteres)
            int nbCaracteres = (int)(pourcent / 2.0f);
            if (nbCaracteres > 50) {
                nbCaracteres = 50;
            }

            for (int i = 0; i < nbCaracteres; i++) {
                printf("#");
            }
            printf("\n");
        }

        p = p->suivant;
    }
}







// Lit proprement le premier caractere saisi par l'utilisateur
static char lireChoix(void) {
    char buf[16];
    printf("\nEntrez votre choix : ");
    while (fgets(buf, sizeof(buf), stdin) != NULL) { 
        if (buf[0] != '\n' && buf[0] != '\r') { //pour eviter que le premier element rentré soit un \n"
                                                // "\r" pour la compatibilité windows
            return buf[0];
        }
    }
    return '0';
}










// Menu interactif du mode AGE_DATA
void menuAgeData(PChainon tete) {
    char choix;
    int filtre1, filtre2;

    do {
        printf("\n===== AGE DATA =====\n");
        printf("1 - Statistiques par genre\n");
        printf("2 - Statistiques par role\n");
        printf("3 - Statistiques avec filtres combines\n");
        printf("0 - Quitter\n");

        choix = lireChoix();

        switch (choix) {
            case '1':
                printf("\n--- Hommes ---\n");
                afficherChainon(tete, 1, 0);

                printf("\n--- Femmes ---\n");
                afficherChainon(tete, 2, 0);
                break;

            case '2':
                printf("\n--- Conducteurs ---\n");
                afficherChainon(tete, 0, 1);

                printf("\n--- Passagers ---\n");
                afficherChainon(tete, 0, 2);

                printf("\n--- Pietons ---\n");
                afficherChainon(tete, 0, 3);
                break;

            case '3':
                printf("\nChoisissez le genre :\n");
                printf("0 - Tous les genres\n");
                printf("1 - Hommes\n");
                printf("2 - Femmes\n");
                filtre1 = lireChoix() - '0';

                printf("\nChoisissez le role :\n");
                printf("0 - Tous les roles\n");
                printf("1 - Conducteurs\n");
                printf("2 - Passagers\n");
                printf("3 - Pietons\n");
                filtre2 = lireChoix() - '0';

                if (filtre1 >= 0 && filtre1 <= 2 && filtre2 >= 0 && filtre2 <= 3) {
                    printf("\n--- Resultats filtres ---\n");
                    afficherChainon(tete, filtre1, filtre2);
                } else {
                    printf("Erreur : filtres invalides.\n");
                }
                break;

            case '0':
                printf("Fin du mode AGE_DATA.\n");
                break;

            default:
                printf("Choix invalide, veuillez recommencer.\n");
                break;
        }
    } while (choix != '0');
}








// Libere toute la memoire allouee pour la liste chainee
void libererListe(PChainon tete) {
    PChainon suivant;
    while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}









// Fonction principale du module appelee depuis le main
int ageData(char nomFichier[]) {
    FILE* f = fopen(nomFichier, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nomFichier);
        return 1;
    }

    PChainon tete = NULL;
    tete = chargerChainon(tete, f);
    fclose(f);

    menuAgeData(tete);
    libererListe(tete);

    return 0;
}






//==================================================
//tests


int main(){
    char fichier[50];
    printf("Nom du fichier : ");
    if (scanf("%49s", fichier) != 1) {
        printf("Erreur de lecture du nom de fichier.\n");
        return 1;
    }

    return ageData(fichier);
}






/*
int main(int argc, char* argv[]) {
    // Verification du nombre d'arguments : ./exe <MODE> <fichier.csv>
    if (argc != 3) {
        printf("Erreur : nombre d'arguments invalide.\n");
        printf("Utilisation : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", argv[0]);
        return 1;
    }

    char* mode = argv[1];
    char* fichier = argv[2];

    if (strcmp(mode, "AGE_DATA") == 0) {
        return ageData(fichier);
    } else if (strcmp(mode, "YEAR_DATA") == 0) {
        printf("Mode YEAR_DATA non encore branche.\n");
        return 1;
    } else if (strcmp(mode, "CRASH_DATA") == 0) {
        printf("Mode CRASH_DATA non encore branche.\n");
        return 1;
    } else {
        printf("Erreur : mode '%s' inconnu.\n", mode);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }
}

*/
