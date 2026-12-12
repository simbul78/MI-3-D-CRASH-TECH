#include "../include/age_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>





// Alloue un nouveau maillon pour un age donne et remet tous ses compteurs a zero
PChainon creerChainon(int age) {
    PChainon nouv = malloc(sizeof(Chainon));
    if (nouv == NULL) {
        printf("Erreur : impossible d'allouer la memoire pour un chainon.\n");
        exit(1);
    }

    nouv->age = age;
    nouv->suivant = NULL;

    // On nettoie la grille [genre][role] avant de commencer a compter
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            nouv->nb[i][j] = 0;
        }
    }

    return nouv;
}








// Parcourt la liste triee pour voir si cet age existe deja :
// - s'il est la, on met *n a 1 et on renvoie directement son maillon
// - sinon, on met *n a 0 et on renvoie le maillon juste avant (ou NULL si on doit inserer tout devant)
PChainon rechercherChainon(PChainon tete, int age, int* n) {
    PChainon p = tete;
    *n = 0;

    // Liste vide ou age plus petit que le premier element : il faudra inserer en tete
    if (tete == NULL || age < tete->age) {
        return NULL;
    }

    while (p != NULL) {
        if (p->age == age) {
            *n = 1;
            return p;
        }
        // On s'arrete des que le maillon suivant est plus grand (ou en fin de liste)
        if (p->suivant == NULL || p->suivant->age > age) {
            return p;
        }
        p = p->suivant;
    }

    return NULL;
}








// Lit tout le CSV ligne par ligne et range les personnes dans la liste triee par age
PChainon chargerChainon(PChainon tete, FILE* f) {
    char ligne[512];

    // On saute la premiere ligne qui contient juste les noms des colonnes
    if (fgets(ligne, sizeof(ligne), f) == NULL) {
        return tete;
    }

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        int annee = 0;
        int role = 0;
        int genre = 0;
        int naissance = 0;

        // On coupe la ligne aux ';' pour ne garder que les 4 colonnes qui nous interessent :
        // 0 = annee de l'accident, 4 = role (conducteur/passager/pieton), 6 = genre, 7 = annee de naissance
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

        // Petit filtre de securite pour ignorer les lignes incompletes ou aberrantes du CSV
        if ((genre == 1 || genre == 2) && (role >= 1 && role <= 3) &&
            (naissance > 1890 && naissance <= annee)) {

            int age = annee - naissance;
            int trouve = 0;
            PChainon p = rechercherChainon(tete, age, &trouve);

            // Si c'est la premiere fois qu'on croise cet age, on cree le maillon et on le glisse au bon endroit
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

            // On decale de -1 parce que le CSV numerote a partir de 1 alors que notre tableau commence a 0
            p->nb[genre - 1][role - 1]++;
        }
    }

    return tete;
}







// Calcule un pourcentage en evitant la division par zero si le filtre ne renvoie personne
float pourcentage(int partie, int total) {
    if (total == 0) {
        return 0.0f;
    }
    return ((float)partie / total) * 100.0f;
}







// Additionne les effectifs d'un maillon selon les filtres choisis (0 = on prend tout)
// filtre1 correspond au genre et filtre2 au role de l'usager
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







// Affiche la pyramide des ages dans le terminal avec une barre visuelle en '#'
void afficherChainon(PChainon tete, int filtre1, int filtre2) {
    PChainon p = tete;
    int total = 0;

    // On fait un premier tour pour connaitre le total global avant de pouvoir calculer les %
    while (p != NULL) {
        total += effectif(p, filtre1, filtre2);
        p = p->suivant;
    }

    if (total == 0) {
        printf("Aucune personne correspondante.\n");
        return;
    }

    // Deuxieme tour : on affiche uniquement les ages ou il y a du monde
    p = tete;
    while (p != NULL) {
        int nombre = effectif(p, filtre1, filtre2);
        float pourcent = pourcentage(nombre, total);

        if (nombre > 0) {
            // %6d permet de garder la barre '|' bien alignee meme avec de gros effectifs
            printf("%3d ans : %6.2f %% (%6d) | ", p->age, pourcent, nombre);

            // On met 1 '#' par tranche de 2 % en plafonnant a 50 pour ne pas casser l'affichage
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







// Regroupe les ages en 5 grandes tranches pour avoir une vue plus synthetique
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

    // On range chaque maillon dans la bonne tranche et on cumule le total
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

    // Affichage des 5 tranches avec le meme format que la pyramide detaillee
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







// Recupere proprement le premier caractere tape par l'utilisateur sans garder le '\n' dans le buffer
static char lireChoix(void) {
    char buf[16];
    printf("\nEntrez votre choix : ");
    while (fgets(buf, sizeof(buf), stdin) != NULL) { 
        // On ignore les retours a la ligne vides (\r gere aussi les fins de ligne Windows)
        if (buf[0] != '\n' && buf[0] != '\r') {
            return buf[0];
        }
    }
    return '0';
}










// Boucle principale du menu interactif pour explorer les stats par age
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

                // On verifie que l'utilisateur n'a pas tape un chiffre hors menu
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








// Libere proprement chaque maillon de la liste avant de quitter le module
void libererListe(PChainon tete) {
    PChainon suivant;
    while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}









// Point d'entree du mode AGE_DATA appele depuis le main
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
