
#include "../include/annee_data.h"


// Prépare le tableau en mettant toutes les statistiques à zéro.
void initialiserTableau(stat_annee statistiques[]) {

    for (int i = 0; i < NB_ANNEE; i++) {

        statistiques[i].annee = 2005 + i;

        statistiques[i].nbaccidents = 0;
        statistiques[i].nbindemnes = 0;
        statistiques[i].nbmorts = 0;
        statistiques[i].nbblesses_graves = 0;
        statistiques[i].nbblesses_leger = 0;
    }
}


// Affiche les statistiques de toutes les années.
void afficheTableau(stat_annee statistiques[]) {

    printf("ANNEE | ACCIDENTS | INDEMNES | MORTS | BLESSES GRAVES | BLESSES LEGERS\n");

    for (int i = 0; i < NB_ANNEE; i++) {

        printf("%d | ", statistiques[i].annee);
        printf("%d | ", statistiques[i].nbaccidents);
        printf("%d | ", statistiques[i].nbindemnes);
        printf("%d | ", statistiques[i].nbmorts);
        printf("%d | ", statistiques[i].nbblesses_graves);
        printf("%d\n", statistiques[i].nbblesses_leger);
    }
}


// Fonction utilisée par qsort pour classer les accidents par année et par identifiant.
int comparerAccidents(const void *a, const void *b) {

    const accident *accident1 = (const accident *)a;
    const accident *accident2 = (const accident *)b;

    if (accident1->annee < accident2->annee)
        return -1;

    if (accident1->annee > accident2->annee)
        return 1;

    if (accident1->id_accident < accident2->id_accident)
        return -1;

    if (accident1->id_accident > accident2->id_accident)
        return 1;

    return 0;
}


// Lit le CSV et récupère les informations nécessaires pour faire les statistiques.
void LireCsv(stat_annee statistiques[], char chemin[]) {

    FILE *fichier = fopen(chemin, "r");

    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier\n");
        return;
    }

    char ligne[1000];

    // On utilise un tableau dynamique pour stocker les accidents.
    int capacite = 10000;
    int nbAccidents = 0;

    accident *tableauAccidents = malloc(capacite * sizeof(accident));

    if (tableauAccidents == NULL) {
        printf("Erreur d'allocation memoire\n");
        fclose(fichier);
        return;
    }

    // On passe la première ligne car elle contient les noms des colonnes.
    fgets(ligne, sizeof(ligne), fichier);

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {

        int colonne = 0;
        int debut = 0;

        int annee = 0;
        int id_accident = 0;
        int gravite = 0;

        // On parcourt la ligne pour récupérer les colonnes qui nous intéressent.
        for (int i = 0; ; i++) {

            if (ligne[i] == ';' || ligne[i] == '\n' ||
                ligne[i] == '\r' || ligne[i] == '\0') {

                char separateur = ligne[i];

                ligne[i] = '\0';

                // Première colonne : année de l'accident.
                if (colonne == 0)
                    annee = atoi(&ligne[debut]);

                // Deuxième colonne : identifiant de l'accident.
                else if (colonne == 1)
                    id_accident = atoi(&ligne[debut]);

                // Sixième colonne : gravité de la victime.
                else if (colonne == 5)
                    gravite = atoi(&ligne[debut]);

                colonne++;
                debut = i + 1;

                if (separateur == '\n' || separateur == '\r' ||
                    separateur == '\0') {
                    break;
                }
            }
        }

        // On calcule l'indice correspondant à l'année dans notre tableau.
        int indice = annee - ANNEE_DEBUT;

        if (indice >= 0 && indice < NB_ANNEE) {

            // Selon la gravité, on augmente le compteur correspondant.
            if (gravite == 1)
                statistiques[indice].nbindemnes++;

            else if (gravite == 2)
                statistiques[indice].nbmorts++;

            else if (gravite == 3)
                statistiques[indice].nbblesses_graves++;

            else if (gravite == 4)
                statistiques[indice].nbblesses_leger++;


            // Si le tableau est plein, on double sa capacité.
            if (nbAccidents == capacite) {

                capacite = capacite * 2;

                accident *nouveauTableau = realloc(
                    tableauAccidents,
                    capacite * sizeof(accident)
                );

                if (nouveauTableau == NULL) {
                    printf("Erreur d'allocation memoire\n");
                    free(tableauAccidents);
                    fclose(fichier);
                    return;
                }

                tableauAccidents = nouveauTableau;
            }

            // On garde l'année et l'identifiant pour pouvoir repérer les doublons.
            tableauAccidents[nbAccidents].annee = annee;
            tableauAccidents[nbAccidents].id_accident = id_accident;

            nbAccidents++;
        }
    }

    fclose(fichier);


    // On trie les accidents pour que ceux qui ont le même identifiant soient regroupés.
    // Cela permet aussi de gérer les lignes du CSV qui ne sont pas dans l'ordre.
    qsort(tableauAccidents, nbAccidents, sizeof(accident),
          comparerAccidents);


    // On parcourt le tableau trié pour compter chaque accident une seule fois.
    for (int i = 0; i < nbAccidents; i++) {

        if (i == 0 ||
            tableauAccidents[i].annee != tableauAccidents[i - 1].annee ||
            tableauAccidents[i].id_accident != tableauAccidents[i - 1].id_accident) {

            int indice = tableauAccidents[i].annee - ANNEE_DEBUT;

            statistiques[indice].nbaccidents++;
        }
    }

    // On libère la mémoire utilisée une fois le traitement terminé.
    free(tableauAccidents);
}


// Affiche les statistiques d'une année précise.
void afficherStatistiquesAnnee(stat_annee statistiques[], int annee) {

    int indice = annee - ANNEE_DEBUT;

    if (indice < 0 || indice >= NB_ANNEE) {

        printf("Annee invalide. Choisissez entre 2005 et 2024.\n");
    }
    else {

        printf("STATISTIQUES DE %d\n", annee);

        printf("Nombre d'accidents : %d\n", statistiques[indice].nbaccidents);
        printf("Nombre d'indemnes : %d\n", statistiques[indice].nbindemnes);
        printf("Nombre de morts : %d\n", statistiques[indice].nbmorts);
        printf("Nombre de blesses graves : %d\n", statistiques[indice].nbblesses_graves);
        printf("Nombre de blesses legers : %d\n", statistiques[indice].nbblesses_leger);
    }
}


// Vide ce qui reste dans le buffer après une saisie.
void viderBuffer(void) {

    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
    }
}


// Gère les différents choix proposés dans le menu.
void menuYearData(stat_annee statistiques[]) {

    int choix = 0;
    int annee = 0;

    do {

        printf("\n\n MENU CRASH TECH \n\n");

        printf("1. Consulter les statistiques d'une annee\n\n");
        printf("2. Afficher toutes les statistiques\n\n");
        printf("3. Consulter la meilleure et la pire annee\n\n");
        printf("4. Quitter\n\n");

        printf("Votre choix : ");

        // On vérifie que la saisie est bien un nombre.
        if (scanf("%d", &choix) != 1) {

            printf("Saisie invalide. Entrez un nombre.\n");

            viderBuffer();

            choix = 0;
            continue;
        }

        viderBuffer();

        if (choix == 1) {

            printf("Choisissez une annee (2005-2024) : ");

            if (scanf("%d", &annee) != 1) {

                printf("Saisie invalide. Entrez une annee.\n");

                viderBuffer();
                continue;
            }

            viderBuffer();

            if (annee < 2005 || annee > 2024) {

                printf("Annee invalide, choisissez entre 2005 et 2024.\n\n");
            }
            else {

                afficherStatistiquesAnnee(statistiques, annee);
            }
        }

        else if (choix == 2) {

            afficheTableau(statistiques);
        }

        else if (choix == 3) {

            afficherMeilleurePireAnnee(statistiques);
        }

        else if (choix == 4) {

            printf("\nConsultation terminee\n");
        }

        else {

            printf("\nChoix invalide. Choisissez 1, 2, 3 ou 4.\n");
        }

    } while (choix != 4);
}


// Cherche l'année avec le plus et le moins de résultats pour chaque catégorie.
void afficherMeilleurePireAnnee(stat_annee statistiques[]) {

    int meilleureAccident = 0;
    int pireAccident = 0;

    int meilleureMort = 0;
    int pireMort = 0;

    int meilleureBlessesGraves = 0;
    int pireBlessesGraves = 0;

    int meilleureBlessesLegers = 0;
    int pireBlessesLegers = 0;

    // On compare les statistiques de chaque année pour trouver les extrêmes.
    for (int i = 1; i < NB_ANNEE; i++) {

        if (statistiques[i].nbaccidents < statistiques[meilleureAccident].nbaccidents)
            meilleureAccident = i;

        if (statistiques[i].nbaccidents > statistiques[pireAccident].nbaccidents)
            pireAccident = i;


        if (statistiques[i].nbmorts < statistiques[meilleureMort].nbmorts)
            meilleureMort = i;

        if (statistiques[i].nbmorts > statistiques[pireMort].nbmorts)
            pireMort = i;


        if (statistiques[i].nbblesses_graves < statistiques[meilleureBlessesGraves].nbblesses_graves)
            meilleureBlessesGraves = i;

        if (statistiques[i].nbblesses_graves > statistiques[pireBlessesGraves].nbblesses_graves)
            pireBlessesGraves = i;


        if (statistiques[i].nbblesses_leger < statistiques[meilleureBlessesLegers].nbblesses_leger)
            meilleureBlessesLegers = i;

        if (statistiques[i].nbblesses_leger > statistiques[pireBlessesLegers].nbblesses_leger)
            pireBlessesLegers = i;
    }

    // Affiche les années qui ont les valeurs les plus faibles et les plus élevées.
    printf("\nMEILLEURES ET PIRES ANNEES\n");

    printf("\nACCIDENTS :\n");

    printf("Meilleure annee : %d (%d accidents)\n",
           statistiques[meilleureAccident].annee,
           statistiques[meilleureAccident].nbaccidents);

    printf("Pire annee : %d (%d accidents)\n",
           statistiques[pireAccident].annee,
           statistiques[pireAccident].nbaccidents);


    printf("\nMORTS :\n");

    printf("Meilleure annee : %d (%d morts)\n",
           statistiques[meilleureMort].annee,
           statistiques[meilleureMort].nbmorts);

    printf("Pire annee : %d (%d morts)\n",
           statistiques[pireMort].annee,
           statistiques[pireMort].nbmorts);


    printf("\nBLESSES GRAVES :\n");

    printf("Meilleure annee : %d (%d)\n",
           statistiques[meilleureBlessesGraves].annee,
           statistiques[meilleureBlessesGraves].nbblesses_graves);

    printf("Pire annee : %d (%d)\n",
           statistiques[pireBlessesGraves].annee,
           statistiques[pireBlessesGraves].nbblesses_graves);


    printf("\nBLESSES LEGERS :\n");

    printf("Meilleure annee : %d (%d)\n",
           statistiques[meilleureBlessesLegers].annee,
           statistiques[meilleureBlessesLegers].nbblesses_leger);

    printf("Pire annee : %d (%d)\n",
           statistiques[pireBlessesLegers].annee,
           statistiques[pireBlessesLegers].nbblesses_leger);
}


// Lance le module YEAR_DATA.
int yearData(char chemin[]) {

    stat_annee statistiques[NB_ANNEE];

    // On commence par initialiser les statistiques, puis on lit le CSV.
    initialiserTableau(statistiques);

    LireCsv(statistiques, chemin);

    // Une fois les données chargées, on affiche le menu.
    menuYearData(statistiques);

    return 0;
}
