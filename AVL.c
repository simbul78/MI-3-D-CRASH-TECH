#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
typedef struct victime{
    int location;
    int type_utilisateur;
    int gravité;
    int genre;
    int annee_naissance;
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
    char cle[64];
    int année;
    int collisionid;
    pvoiture voiture;
    struct crash *fg;
    struct crash *fd;
    int equilibre;
}crash;
typedef crash *pcrash;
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
pvictime creationvictime(int location,int type_utilisateur,int gravité,int genre,int annee_naissance ){
        pvictime n = malloc(sizeof(victime));
        if(n == NULL) exit(0);
        n->annee_naissance = annee_naissance;
        n->genre = genre;
        n->gravité = gravité;
        n->type_utilisateur = type_utilisateur;
        n->location = location;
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
pvoiture creationvoiture(int el,int raison_accident,pvictime v){
        pvoiture n = malloc(sizeof(voiture));
        if(n == NULL) exit(0);
        n->vehicleid = el;
        n->raison_accident = raison_accident;
        n->v = v;
        n->voituresuivant = NULL;
        return n;
}
pcrash creationcrash(int annee,int collisionid, pvoiture voiture){
        pcrash n = malloc(sizeof(crash));
        if(n == NULL) exit(0);
        n->collisionid =collisionid;
        n->année = annee;
        snprintf(n->cle,sizeof(n->cle),"%d_%d",annee,collisionid);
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

pcrash insertion(pcrash A,int annee,int collisionid,pvoiture voiture, int *h){
    if(A == NULL){
        *h = 1;
        return creationcrash(annee,collisionid, voiture);
    }
    else if(collisionid <A->collisionid){
        A->fg = insertion(A->fg,annee,collisionid, voiture, h);
        *h = -*h;
    }
    else if(collisionid >A->collisionid){
        A->fd = insertion(A->fd,annee,collisionid,voiture, h);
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
pcrash suppMinAVL(pcrash A,int * h,long long *e){
        pcrash tmp;
        if(A->fg == NULL){
            *e = A->collisionid;
            *h = -1;
            tmp =A;
            A= A->fd;
            free(tmp);
            return A;
        }
        else{
            A->fg = suppMinAVL(A->fg,h,e);
            *h = -*h;
        }
        if(*h != 0){
        A->equilibre += *h;
        A = equilibrageAVL(A);
        if(A->equilibre == 0) *h = -1;
        else *h =0;
    }
    return A;

}
pcrash suppresionAVL(pcrash A, int e, int * h){
    pcrash tmp;
    if(A==NULL){
        *h = 0;
        return A;
    }
    else if(e> A->collisionid){
        A->fd = suppresionAVL(A->fd,e,h);
    }
    else if(e< A->collisionid){
        A->fg = suppresionAVL(A->fg,e,h);
        *h = -*h;
    }
    else if(existeFilsDroit(A)){
        A->fd = suppMinAVL(A->fd,h,&(A->collisionid));
    }
    else{
        tmp = A;
        A = A->fg;
        free(tmp);
        *h = -1;
        return A;
    }
    if(*h != 0){
        A->equilibre += *h;
        A = equilibrageAVL(A);
        if(A->equilibre == 0) *h = -1;
        else *h =0;
    }
    return A;
}
pcrash lire_csv_crash(const char *chemin_fichier, pcrash racine){
    FILE * f = fopen(chemin_fichier,"r");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier\n");
        return NULL;
    }
    int annee;
    int id_collision;
    //voiture
    int vehicleid;
    int el;
    int raison_accident;
    //victime
    int annee_naissance;
    int location;
    int type_utilisateur;
    int genre;
    int gravité;
    char ligne[1024];
    int h = 0;
    char cle[64];
    fgets(ligne,sizeof(ligne),f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&annee,&id_collision,&vehicleid,&location,&type_utilisateur,&gravité,&genre,&annee_naissance,&raison_accident)==9){
            snprintf(cle,sizeof(cle),"%d_%d",annee,id_collision);
            pcrash c1 = recherche_crash(racine, cle);
            pvoiture v1 = recherche_voiture(c1,vehicleid);
            pvictime v = recherche_victime(v1,location,type_utilisateur,genre,gravité);
            if(c1 == NULL){
                v = creationvictime(location,type_utilisateur,gravité,genre,annee_naissance);
                v1 = creationvoiture(vehicleid,raison_accident,v);
                racine = insertion(racine,annee, id_collision, v1, &h);
            }
            else{
                if(v1 ==NULL){
                    v = creationvictime(location,type_utilisateur,gravité,genre,annee_naissance);
                    v1 = creationvoiture(vehicleid,raison_accident,v);
                    ajouter_voiture(c1,v1);
                }
                else{
                    if(v==NULL){
                        v = creationvictime(location,type_utilisateur,gravité,genre,annee_naissance);
                        ajouter_victime(v1,v);
                    }
                }

            }
    }
    fclose(f);
    return racine;
}
int main(int argc, char* argv[1]){
    if(argc <2){
        printf("ERREUR");
    }


}
