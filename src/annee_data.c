
#include "../include/annee_data.h"

// Initialise le tableau des statistiques pour les années 2005 à 2024.
void initialiserTableau(stat_annee statistiques[]) {

    for (int i = 0; i < NB_ANNEE; i++) {

        statistiques[i].annee = 2005 + i;

        // Tous les compteurs sont initialisés à zéro.
        statistiques[i].nbaccidents = 0;
        statistiques[i].nbindemnes = 0;
        statistiques[i].nbmorts = 0;
        statistiques[i].nbblesses_graves = 0;
        statistiques[i].nbblesses_leger = 0;
    }
}


// Affiche les statistiques de toutes les années dans un tableau.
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


// Compare deux accidents pour les trier par année puis par identifiant.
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


// Lit le fichier CSV et calcule les statistiques de chaque année.
void LireCsv(stat_annee statistiques[], char chemin[]) {

    // Ouvre le fichier CSV en lecture.
    FILE *fichier = fopen(chemin, "r");

    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier\n");
        return;
    }

    char ligne[1000];

    // Prépare un tableau dynamique pour enregistrer les accidents.
    int capacite = 10000;
    int nbAccidents = 0;

    accident *tableauAccidents = malloc(capacite * sizeof(accident));

    if (tableauAccidents == NULL) {
        printf("Erreur d'allocation memoire\n");
        fclose(fichier);
        return;
    }

    // Ignore la première ligne qui contient les noms des colonnes.
    fgets(ligne, sizeof(ligne), fichier);

    // Lit le fichier ligne par ligne jusqu'à la fin.
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {

        int colonne = 0;
        int debut = 0;

        int annee = 0;
        int id_accident = 0;
        int gravite = 0;

        // Parcourt la ligne pour récupérer les colonnes utiles.
        for (int i = 0; ; i++) {

            // Repère la fin d'une colonne grâce au séparateur.
            if (ligne[i] == ';' || ligne[i] == '\n' ||
                ligne[i] == '\r' || ligne[i] == '\0') {

                char separateur = ligne[i];

                ligne[i] = '\0';

                // Récupère l'année dans la première colonne.
                if (colonne == 0)
                    annee = atoi(&ligne[debut]);

                // Récupère l'identifiant de l'accident.
                else if (colonne == 1)
                    id_accident = atoi(&ligne[debut]);

                // Récupère la gravité dans la sixième colonne.
                else if (colonne == 5)
                    gravite = atoi(&ligne[debut]);

                colonne++;
                debut = i + 1;

                // Arrête la lecture lorsque la ligne est terminée.
                if (separateur == '\n' || separateur == '\r' ||
                    separateur == '\0') {
                    break;
                }
            }
        }

        // Calcule la position de l'année dans le tableau des statistiques.
        int indice = annee - ANNEE_DEBUT;

        // Vérifie que l'année est comprise entre 2005 et 2024.
        if (indice >= 0 && indice < NB_ANNEE) {

            // Incrémente le compteur correspondant à la gravité de la victime.
            if (gravite == 1)
                statistiques[indice].nbindemnes++;

            else if (gravite == 2)
                statistiques[indice].nbmorts++;

            else if (gravite == 3)
                statistiques[indice].nbblesses_graves++;

            else if (gravite == 4)
                statistiques[indice].nbblesses_leger++;


            // Agrandit le tableau lorsque sa capacité maximale est atteinte.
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

            // Enregistre l'année et l'identifiant de l'accident.
            tableauAccidents[nbAccidents].annee = annee;
            tableauAccidents[nbAccidents].id_accident = id_accident;

            nbAccidents++;
        }
    }

    // Ferme le fichier après avoir terminé sa lecture.
    fclose(fichier);


    // Trie les accidents par année et par identifiant.
    // Cela permet de traiter correctement un CSV dont les lignes sont mélangées.
    qsort(tableauAccidents, nbAccidents, sizeof(accident),
          comparerAccidents);


    // Compte chaque accident une seule fois.
    for (int i = 0; i < nbAccidents; i++) {

        // Un accident est compté si son couple année / identifiant
        // est différent de celui de la ligne précédente.
        if (i == 0 ||
            tableauAccidents[i].annee != tableauAccidents[i - 1].annee ||
            tableauAccidents[i].id_accident != tableauAccidents[i - 1].id_accident) {

            int indice = tableauAccidents[i].annee - ANNEE_DEBUT;

            statistiques[indice].nbaccidents++;
        }
    }

    // Libère la mémoire utilisée par le tableau dynamique.
    free(tableauAccidents);
}


// Affiche les statistiques d'une année choisie par l'utilisateur.
void afficherStatistiquesAnnee(stat_annee statistiques[], int annee) {

    int indice = annee - ANNEE_DEBUT;

    // Vérifie que l'année demandée existe dans le tableau.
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


// Vide le buffer pour supprimer les caractères restants après une saisie.
void viderBuffer(void) {

    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
    }
}


// Affiche le menu et permet à l'utilisateur de choisir une opération.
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

        // Vérifie que l'utilisateur a bien saisi un nombre.
        if (scanf("%d", &choix) != 1) {

            printf("Saisie invalide. Entrez un nombre.\n");

            viderBuffer();

            choix = 0;
            continue;
        }

        viderBuffer();

        if (choix == 1) {

            printf("Choisissez une annee (2005-2024) : ");

            // Vérifie que l'année saisie est bien un nombre.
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


// Recherche les années ayant le minimum et le maximum pour chaque statistique.
void afficherMeilleurePireAnnee(stat_annee statistiques[]) {

    // Indices des années avec le moins et le plus d'accidents.
    int meilleureAccident = 0;
    int pireAccident = 0;

    // Indices des années avec le moins et le plus de morts.
    int meilleureMort = 0;
    int pireMort = 0;

    // Indices des années avec le moins et le plus de blessés graves.
    int meilleureBlessesGraves = 0;
    int pireBlessesGraves = 0;

    // Indices des années avec le moins et le plus de blessés légers.
    int meilleureBlessesLegers = 0;
    int pireBlessesLegers = 0;

    // Parcourt les années pour comparer leurs statistiques.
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

    // Affiche les résultats des comparaisons.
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


// Fonction principale du module YEAR_DATA.
int yearData(char chemin[]) {

    stat_annee statistiques[NB_ANNEE];

    // Initialise les statistiques avant de lire le fichier CSV.
    initialiserTableau(statistiques);

    // Récupère les données du fichier et calcule les statistiques.
    LireCsv(statistiques, chemin);

    // Lance le menu de consultation.
    menuYearData(statistiques);

    return 0;
}
