#include <stdio.h>
#include <string.h>
#include "../include/age_data.h"
#include "../include/annee_data.h"
#include "../include/crash_data.h"

int main(int argc, char* argv[]) {
    // Verification du nombre d'arguments : ./crashTech <MODE> <fichier.csv>
    if (argc != 3) {
        printf("Erreur : nombre d'arguments invalide.\n");
        printf("Utilisation : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", argv[0]);
        return 1;
    }

    char* mode = argv[1];
    char* fichier = argv[2];

    if (strcmp(mode, "AGE_DATA") == 0) {
        return ageData(fichier) ? 0 : 1;
    } else if (strcmp(mode, "YEAR_DATA") == 0) {
        return yearData(fichier) ? 0 : 1;
    } else if (strcmp(mode, "CRASH_DATA") == 0) {
        return crashData(fichier) ? 0 : 1;
    } else {
        printf("Erreur : mode '%s' inconnu.\n", mode);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }
}
