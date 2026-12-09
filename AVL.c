#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
typedef struct victime{
    int location;
    int type_utilisateur;
    int genre;
    int année_naissance;
    int gravité;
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
    char clé;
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
pvictime creationvictime(int age,int genre,int gravité, int type_utilisateur){
        pvictime n = malloc(sizeof(victime));
        if(n == NULL) exit(0);
        n->année_naissance = age;
        n->genre = genre;
        n->gravité = gravité;
        n->type_utilisateur = type_utilisateur;
        n->vicsuivant = NULL;
        return n;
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
pcrash creationcrash(int collisionid, pvoiture voiture){
        pcrash n = malloc(sizeof(crash));
        if(n == NULL) exit(0);
        n->collisionid=collisionid;
        n->voiture = voiture;
        n->fg = NULL;
        n->fd = NULL;
        return n;
}


pcrash RotationDroite(pcrash a){
    pcrash pivot;
    if(pivot ==NULL) exit(2);
    int eq_a;
    int eq_p;
    pivot = a->fd;
    a->fg = pivot->fd;
    pivot->fg = a;
    eq_a = a->equilibre;
    eq_p = pivot->equilibre;
    eq_a = eq_a - min(eq_p,0) +1;
    eq_p = max(1+eq_p,max(2+eq_a,2+eq_a + eq_p));
    a = pivot;
    return a;
}
pcrash RotationGauche(pcrash a){
    pcrash pivot;
    if(pivot ==NULL) exit(2);
    int eq_a;
    int eq_p;
    pivot = a->fg;
    a->fd = pivot->fg;
    pivot->fg = a;
    eq_a = a->equilibre;
    eq_p = pivot->equilibre;
    eq_a = eq_a - max(eq_p,0)-1;
    eq_p = min(eq_p-1,min(eq_p + eq_a +2,eq_a+eq_p-2));
    a = pivot;
    return a;
}
pcrash DoubleRotationG(pcrash a){
    if(a==NULL) exit(1);
    a->fg = RotationDroite(a->fg);
    a = RotationGauche(a);
    return a;
}
pcrash DoubleRotationD(pcrash a){
    a->fd = RotationGauche(a->fd);
    a = RotationDroite(a);
    return a;
}
pcrash equilibrageAVL(pcrash a){
    if(a->equilibre >=2){
        if(a->fd->equilibre >= 0){
            return RotationGauche(a);
        }
        return DoubleRotationG(a);
    }
    else if(a->equilibre <=-2){
        if(a->fg->equilibre <= 0){
            return RotationDroite(a);
        }
        return DoubleRotationD(a);
    }
    return a;

}

pcrash insertion(pcrash A,int collisionid,pvoiture voiture, int *h){
    if(A == NULL){
        *h = 1;
        return creationcrash(collisionid,voiture);
    }
    else if(collisionid <A->collisionid){
        A->fg = insertion(A->fg,collisionid,voiture, h);
        *h = -*h;
    }
    else if(collisionid >A->collisionid){
        A->fd = insertion(A->fd,collisionid,voiture, h);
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
int lire_csv_crash(const char *chemin_fichier, pcrash racine){
    FILE * f = fopen(chemin_fichier,"r");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier\n");
        return -1;
    }
    int annee;
    int id_collision;
    //voiture
    int vehicleid;
    int raison_accident;
    //victime
    int location;
    int type_utilisateur;
    int genre;
    int année_naissance;
    int gravité;
    char ligne[1024];
    fgets(ligne,sizeof(ligne),f);
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&annee,&id_collision,&vehicleid,&raison_accident,&location,&type_utilisateur,&genre,&année_naissance,&gravité)==9){
        if(recherche_abr(cle) == 0){
            insertion(racine,id_collision,voiture, h)
        }
        if(recheche_abr(cle) !=0){
            if(recherche_vehicule(vehicleid) != 0){ //reflechir a l'ordre de construction de la fonction
                ajouter_victime(vehicleid);
            }
            else{
                ajouter_vehicule();
            }
        }
    }
        
        

}
int main(int argc, char* argv[1]){
    if(argc <2){
        printf("ERREUR");
    }


}
