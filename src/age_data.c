#include "../include/age_data.h"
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
PChainon chargerChainon(PChainon tete, FILE* f) {
    char ligne[512];

    // On ignore la premiere ligne (en-tete des colonnes)
    if (fgets(ligne, sizeof(ligne), f) == NULL) {
        return tete;
    }

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        int annee = 0;
        int role = 0;
        int genre = 0;
        int naissance = 0;

        // On decoupe la ligne avec les ';' pour recuperer uniquement les colonnes utiles :
        // 0 = year, 4 = user_type, 6 = gender, 7 = birth_year
        int col = 0;
        char* debut = ligne;
        char* fin = NULL;

        while (debut != NULL && col <= 7) {
            fin = strchr(debut, ';');
            if (fin != NULL) {
                *fin = '\0';
            }

            if (col == 0) {
                annee = atoi(debut);
            } else if (col == 4) {
                role = atoi(debut);
            } else if (col == 6) {
                genre = atoi(debut);
            } else if (col == 7) {
                naissance = atoi(debut);
            }

            if (fin != NULL) {
                debut = fin + 1;
            } else {
                debut = NULL;
            }
            col++;
        }

        // On verifie que les donnees sont valides avant de les ajouter
        if ((genre == 1 || genre == 2) && (role >= 1 && role <= 3) &&
            (naissance > 1890 && naissance <= annee)) {

            int age = annee - naissance;
            int trouve = 0;
            PChainon p = rechercherChainon(tete, age, &trouve);

            // Si cet age n'existe pas encore dans la liste, on cree le chainon et on l'insere
            if (trouve == 0) {
                PChainon nouv = creerChainon(age);
                if (p == NULL) {
                    nouv->suivant = tete;
                    tete = nouv;
                } else {
                    nouv->suivant = p->suivant;
                    p->suivant = nouv;
                }
                p = nouv;
            }

            // On ajoute 1 dans la bonne case (indice 0..1 pour genre, 0..2 pour role)
            p->nb[genre - 1][role - 1]++;
        }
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
            printf("%3d ans : %6.2f %% (%6d) | ", p->age, pourcent, nombre);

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







// Affiche les statistiques regroupees par tranches d'age selon les filtres choisis
void afficherTranchesAge(PChainon tete, int filtre1, int filtre2) {
    const int bornesMin[5] = {0, 18, 25, 45, 65};
    const int bornesMax[5] = {17, 24, 44, 64, 200};
    const char* labels[5] = {
        "00-17 ans",
        "18-24 ans",
        "25-44 ans",
        "45-64 ans",
        "  65+ ans"
    };
    int effectifs[5] = {0};
    int total = 0;

    // 1er passage : accumulation des effectifs par tranche et calcul du total
    for (PChainon p = tete; p != NULL; p = p->suivant) {
        int nb = effectif(p, filtre1, filtre2);
        if (nb > 0) {
            for (int t = 0; t < 5; t++) {
                if (p->age >= bornesMin[t] && p->age <= bornesMax[t]) {
                    effectifs[t] += nb;
                    total += nb;
                    break;
                }
            }
        }
    }

    if (total == 0) {
        printf("Aucune personne correspondante.\n");
        return;
    }

    // 2e passage : affichage des tranches et de la barre '#'
    printf("\n--- Repartition par tranches d'age ---\n");
    for (int t = 0; t < 5; t++) {
        float pourcent = pourcentage(effectifs[t], total);
        printf("%s : %6.2f %% (%6d) | ", labels[t], pourcent, effectifs[t]);

        int nbCaracteres = (int)(pourcent / 2.0f);
        if (nbCaracteres > 50) {
            nbCaracteres = 50;
        }
        for (int i = 0; i < nbCaracteres; i++) {
            printf("#");
        }
        printf("\n");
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
        printf("4 - Statistiques par tranches d'age\n");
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

            case '4':
                afficherTranchesAge(tete, 0, 0);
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

/*
int main(){
    char fichier[50];
    printf("Nom du fichier : ");
    if (scanf("%49s", fichier) != 1) {
        printf("Erreur de lecture du nom de fichier.\n");
        return 1;
    }

    return ageData(fichier);
}


*/
