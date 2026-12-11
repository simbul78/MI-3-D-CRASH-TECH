void afficherMeilleurePireAnnee(stat_annee statistiques[]){
    int meilleurAccident = 0;
    int pire accident = 0;

    int meilleurMort = 0;
    int pireMort = 0;

    int meilleurBlessesGraves = 0;
    int pireBlessesGraves = 0;

    int meilleureBlessesLegers = 0;
    int pireBlessesLegers = 0;

    for(int i = 1; i < NB_ANNEE; i++){
        if(stat_annee statistiques[i].nbaccidents < stat_annee statistiques[meilleurAccident].nbaccidents){
            meilleurAccident = i;
        }if(stat_annee statistiques[i].nbaccidents < stat_annee statistiques[pireAccident].nbaccidents){
            pireAccident = i;

        }
    }

   
}
