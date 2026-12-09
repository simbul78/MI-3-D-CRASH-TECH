
pvoiture ajoutervoiture(pvoiture liste, int vehicleid, int purpose, pvictime v) {
    pvoiture nouvelle = creationvoiture(vehicleid, purpose, v);

    if (liste == NULL) {
        return nouvelle;
    }

   pvoiture courant = liste;

   while(courant != NULL){
        courant = courant -> voituresuivant; 
   }

   courant -> voiturtesuivant = nouvelle;

   return liste;
}
