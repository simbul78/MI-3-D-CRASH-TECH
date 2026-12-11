#include "../include/crash_data.h"
int min(int a, int b) {
    return (a < b) ? a : b;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}
int existeFilsGauche(pcrash a) {
    return (a != NULL && a->fg != NULL);
}

int existeFilsDroit(pcrash a) {
    return (a != NULL && a->fd != NULL);
}
pvictime creationvictime(int emplacement,int type_utilisateur,int gravite,int genre,int annee_naissance ){
        pvictime n = malloc(sizeof(victime));
        if(n == NULL) exit(0);
        n->annee_naissance = annee_naissance;
        n->genre = genre;
        n->gravite = gravite;
        n->type_utilisateur = type_utilisateur;
        n->emplacement = emplacement;
        n->vicsuivant = NULL;
        return n;
}
// Ajoute une victime déjà créée en tête de la liste des victimes d'une voiture
void ajouter_victime(pvoiture voiture, pvictime nouvelle_victime) {
    if (voiture == NULL || nouvelle_victime == NULL) {
        return;
    }
    nouvelle_victime->vicsuivant = voiture->v;
    voiture->v = nouvelle_victime;
}
// Ajoute une voiture déjà créée en tête de la liste des voitures d'un crash
void ajouter_voiture(pcrash accident, pvoiture nouvelle_voiture) {
    if (accident == NULL || nouvelle_voiture == NULL) {
        return;
    }
    nouvelle_voiture->voituresuivant = accident->voiture;
    accident->voiture = nouvelle_voiture;
}
pvoiture creationvoiture(int id_voiture,int raison_accident,pvictime v){
        pvoiture n = malloc(sizeof(voiture));
        if(n == NULL) exit(0);
        n->id_voiture = id_voiture;
        n->raison_accident = raison_accident;
        n->v = v;
        n->voituresuivant = NULL;
        return n;
}
pcrash creationcrash(int annee,int id_collision, pvoiture voiture){
        pcrash n = malloc(sizeof(crash));
        if(n == NULL) exit(0);
        n->id_collision =id_collision;
        n->annee = annee;
        snprintf(n->cle,sizeof(n->cle),"%d_%d",annee,id_collision);
        n->voiture = voiture;
        n->fg = NULL;
        n->fd = NULL;
        n->equilibre = 0;
        return n;
}
pcrash rotationDroite(pcrash a) {
    if (a == NULL || a->fg == NULL) {
        return a;
    }
    pcrash pivot = a->fg;
    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->fg = pivot->fd;
    pivot->fd = a;

    a->equilibre = eq_a + 1 - min(eq_p, 0);
    pivot->equilibre = eq_p + 1 + max(a->equilibre, 0);

    return pivot;
}

pcrash rotationGauche(pcrash a) {
    if (a == NULL || a->fd == NULL) {
        return a;
    }
    pcrash pivot = a->fd;
    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->fd = pivot->fg;
    pivot->fg = a;

    a->equilibre = eq_a - 1 - max(eq_p, 0);
    pivot->equilibre = eq_p - 1 + min(a->equilibre, 0);

    return pivot;
}

pcrash doubleRotationGauche(pcrash a) {
    if (a == NULL || a->fd == NULL) {
        return a;
    }
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

pcrash doubleRotationDroite(pcrash a) {
    if (a == NULL || a->fg == NULL) {
        return a;
    }
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

pcrash equilibrageAVL(pcrash a) {
    if (a == NULL) {
        return NULL;
    }
    if (a->equilibre >= 2) {
        if (a->fd != NULL && a->fd->equilibre < 0) {
            return doubleRotationGauche(a);
        }
        return rotationGauche(a);
    }
    if (a->equilibre <= -2) {
        if (a->fg != NULL && a->fg->equilibre > 0) {
            return doubleRotationDroite(a);
        }
        return rotationDroite(a);
    }
    return a;
}

pcrash insertion(pcrash A,int annee,int id_collision,pvoiture voiture, int *h){
    char cle[64];
    snprintf(cle,sizeof(cle),"%d_%d",annee,id_collision);
    if(A == NULL){
        *h = 1;
        return creationcrash(annee,id_collision, voiture);
    }
    else if(strcmp(cle,A->cle)<0){
        A->fg = insertion(A->fg,annee,id_collision, voiture, h);
        *h = -*h;
    }
    else if(strcmp(cle,A->cle)>0){
        A->fd = insertion(A->fd,annee,id_collision,voiture, h);
    }
    else{
        *h = 0;
        return A;
    }
    if(*h != 0){
        A->equilibre = A->equilibre + *h;
        A = equilibrageAVL(A);
        if(A->equilibre == 0) *h = 0;
        else *h = 1;
    }
    return A;
}
pcrash recherche_crash(pcrash racine, char* cle){
    if(racine ==NULL) return NULL;
    if(strcmp(cle, racine->cle)==0){
        return racine;
    }
    else if(strcmp(cle,racine->cle)>0){
        return recherche_crash(racine->fd, cle);
    }
    else{
        return recherche_crash(racine->fg, cle);
    }
    return NULL;
}
pvoiture recherche_voiture(pvoiture voiture, int id_voiture){
    if(voiture == NULL) return NULL;
    if(id_voiture == voiture->id_voiture){
        return voiture;
    }
    else{
        return recherche_voiture(voiture->voituresuivant, id_voiture);
    }
    return NULL;
}
pvictime recherche_victime(pvictime v,int emplacement,int type_utilisateur, int genre, int gravite,int annee_naissance){
    if(v == NULL) return NULL;
    if((emplacement != v->emplacement) || (type_utilisateur != v->type_utilisateur) || (genre != v->genre) || (gravite != v->gravite) || (annee_naissance != v->annee_naissance)){
        return recherche_victime(v->vicsuivant,emplacement,type_utilisateur,genre,gravite,annee_naissance);
    }
    else{
        return v;
    }
    return NULL;
}
pcrash lire_csv_crash(const char *chemin_fichier, pcrash racine){
    FILE * f = fopen(chemin_fichier,"r");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier\n");
        return NULL;
    }
    int annee;int id_collision;int id_voiture;int raison_accident;int annee_naissance;int emplacement;int type_utilisateur;int genre;int gravite;char ligne[1024];int h = 0;char cle[64];
    fgets(ligne,sizeof(ligne),f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&annee,&id_collision,&id_voiture,&emplacement,&type_utilisateur,&gravite,&genre,&annee_naissance,&raison_accident)==9){
            snprintf(cle,sizeof(cle),"%d_%d",annee,id_collision);
            pcrash c1 = recherche_crash(racine, cle);
            pvoiture v1 = (c1 != NULL) ? recherche_voiture(c1->voiture, id_voiture) : NULL;
            pvictime v = (v1 != NULL) ? recherche_victime(v1->v,emplacement,type_utilisateur,genre,gravite,annee_naissance): NULL;
            if(c1 == NULL){
                v = creationvictime(emplacement,type_utilisateur,gravite,genre,annee_naissance);
                v1 = creationvoiture(id_voiture,raison_accident,v);
                h=0;
                racine = insertion(racine,annee, id_collision, v1, &h);
            }
            else{
                if(v1 ==NULL){
                    v = creationvictime(emplacement,type_utilisateur,gravite,genre,annee_naissance);
                    v1 = creationvoiture(id_voiture,raison_accident,v);
                    ajouter_voiture(c1,v1);
                }
                else{
                    if(v==NULL){
                        v = creationvictime(emplacement,type_utilisateur,gravite,genre,annee_naissance);
                        ajouter_victime(v1,v);
                    }
                }

            }
    }
    fclose(f);
    return racine;
}
void liberer_victimes(pvictime v){
    while(v != NULL){
        pvictime vsuiv = v->vicsuivant;
        free(v);
        v = vsuiv;
    }
}
void liberer_voiture(pvoiture voiture){
    while(voiture != NULL){
        pvoiture voiture_suivant = voiture->voituresuivant;
        liberer_victimes(voiture->v);
        free(voiture);
        voiture = voiture_suivant;
    }
}
void liberer_crash(pcrash crash){
    if(crash == NULL){
        return;
    }
    liberer_crash(crash->fg);
    liberer_crash(crash->fd);
    liberer_voiture(crash->voiture);
    free(crash);
}
void affichage_crash(pcrash crash_recherche) {
    if (crash_recherche == NULL) {
        printf("PAS D'ACCIDENTS\n");
        return;
    }
    printf("\n=== Recapitulatif de l'accident (clé : %s) ===\n",crash_recherche->cle);
    pvoiture vactuelle = crash_recherche->voiture;
    int num_voiture = 1;
    if (vactuelle == NULL) {
        printf("  Aucun vehicule associe.\n");
        return;
    }
    while (vactuelle != NULL) {
        printf("  Vehicule #%d -> ID : %d | Type de trajets : %d\n",num_voiture,vactuelle->id_voiture,vactuelle->raison_accident);
        pvictime vic = vactuelle->v;
        int num_victime = 1;
        if (vic == NULL) {
            printf("    Aucune victime associee a ce vehicule.\n");
        }
        else {
            while (vic != NULL) {
                int age = crash_recherche->annee - vic->annee_naissance;
                if (vic->annee_naissance > 0 && age >= 0) {
                    printf("    - Victime #%d : type = %d | genre = %d | age = %d ans | gravité = %d\n",
                    num_victime, vic->type_utilisateur, vic->genre, age, vic->gravite);
                }
                else {
                    printf("    - Victime #%d : type = %d | genre = %d | age = inconnu | gravité = %d\n",
                     num_victime, vic->type_utilisateur, vic->genre, vic->gravite);
                }
                vic = vic->vicsuivant;
                num_victime++;
            }
        }

        vactuelle = vactuelle->voituresuivant;
        num_voiture++;
    }
}
void demande_utilisateurs(pcrash a){
    int annee=0;
    int id_collision=0;
    int ret;
    do{ 
        printf("Quelle annee voulez vous consulter ? : ");
        ret = scanf("%d",&annee);
        if(ret == 0){
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
        }
        if(annee <2005 || annee >2024 || ret == 0){
            printf("Erreur ! l'annee doit etre compris entre 2005 et 2024 ! Recommencer ci-dessous \n");
        }
    }while(annee <2005 || annee >2024 || ret ==0);
    ret = 1;
    do{ 
        printf("Quelle accidents voulez vous consulter ?(id de collision) : ");
        ret = scanf("%d",&id_collision);
        if(ret == 0){
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
        }
        if(id_collision >1286097 || id_collision < 0 || ret ==0){
            printf("Erreur ! l'accident %d n'est pas dans les données ! Recommencer ci-dessous \n",id_collision);
        }
    }while(id_collision >1286097 || id_collision < 0 || ret ==0);
    char cle[64];
    snprintf(cle, sizeof(cle), "%d_%d", annee,id_collision);
    pcrash crash_recherche = recherche_crash(a,cle);
    if(crash_recherche == NULL){
        printf("Erreur ! l'accident n'existe pas ! \n");
    }
    else{
        affichage_crash(crash_recherche);
    }
}

int crashData(const char *chemin_fichier) {
    pcrash a = NULL;
    a = lire_csv_crash(chemin_fichier, a);
    if (a == NULL) {
        return 0;
    }

    demande_utilisateurs(a);

    liberer_crash(a);
    return 1;
}