[readme_md.md](https://github.com/user-attachments/files/36204352/readme_md.md)
# MI-3-D-CRASH-TECH

Programme en langage C permettant d'analyser et de visualiser des statistiques sur les accidents de la route survenus en France entre 2005 et 2024, à partir d'un fichier de données brutes au format `.csv` (source : Observatoire National Interministériel de la Sécurité Routière).

---

## Prérequis

* Un compilateur C (ex. `gcc`)
* L'utilitaire `make`
* Un fichier de données `.csv` respectant le format attendu (colonnes séparées par des points-virgules `;`)

---

## Compilation

Le projet est organisé de manière modulaire (fichiers `.h` et `.c`) et dispose d'un `Makefile` à la racine du dépôt.

* **Compiler le projet :**
  ```bash
  make
  ```
  Cette commande génère l'exécutable `crashTech`.

* **Nettoyer les fichiers objets et l'exécutable :**
  ```bash
  make clean
  ```

---

## Exécution

Le programme prend **obligatoirement deux arguments** en ligne de commande :
1. Le mode de traitement souhaité (`YEAR_DATA`, `AGE_DATA` ou `CRASH_DATA`)
2. Le chemin vers le fichier de données `.csv`

```bash
./crashTech <MODE> <fichier.csv>
```

### Exemples de lancement

* **Statistiques par année (`YEAR_DATA`) :**
  ```bash
  ./crashTech YEAR_DATA data.csv
  ```

* **Statistiques par âge (`AGE_DATA`) :**
  ```bash
  ./crashTech AGE_DATA data.csv
  ```

* **Recherche détaillée d'un accident (`CRASH_DATA`) :**
  ```bash
  ./crashTech CRASH_DATA data.csv
  ```

---

## Utilisation des différents modes

### 1. Mode `YEAR_DATA` (Tableau statique)
Affiche les statistiques d'accidents par année entre **2005 et 2024** :
* Nombre total d'accidents pour l'année sélectionnée
* Répartition selon la gravité (indemnes, tués, blessés graves, blessés légers)
* Navigation interactive par menu permettant de consulter plusieurs années successivement avant de quitter.

### 2. Mode `AGE_DATA` (Liste chaînée)
Affiche une pyramide des âges (pourcentages et visualisation graphique dans le terminal) des personnes impliquées lors de l'accident :
* **Option 1 :** Statistiques par genre (Hommes / Femmes)
* **Option 2 :** Statistiques par type d'usager (Conducteurs / Passagers / Piétons)
* **Option 3 :** Statistiques avec filtres combinés (ex. : uniquement les femmes piétonnes)
* **Option 0 :** Quitter le programme

### 3. Mode `CRASH_DATA` (Arbre AVL + Listes chaînées)
Permet de rechercher un accident précis en saisissant son **année** (`year`) et son **identifiant** (`collision_id`) :
* Affiche la liste des véhicules impliqués (`vehicle_id`) et leur motif de trajet (`purpose`)
* Pour chaque véhicule, liste les victimes associées avec leur âge, leur genre et la gravité de leurs blessures
* Indique explicitement si aucun accident ne correspond à la recherche.

---

## Format du fichier CSV attendu

Le fichier doit contenir une ligne d'en-tête suivie des enregistrements séparés par `;` :
```text
year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose
```

---

## Gestion des erreurs et mémoire

* En cas d'arguments manquants, de mode inconnu, de fichier introuvable ou d'échec d'allocation mémoire, le programme s'arrête proprement avec un message d'erreur explicite.
* Toutes les allocations dynamiques (listes chaînées et arbre AVL) sont libérées avant la fin normale de l'exécution.

---

## Auteurs

Projet réalisé en trinôme — Filière **Pré-ING2 (2026–2027)**, **CY Tech**.
