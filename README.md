# Statistiques de basketball — Projet POO en C++

Application de gestion d'un championnat de basketball : équipes, joueurs, entraîneurs,
matchs et feuilles de statistiques. Elle calcule les moyennes des joueurs, établit le
classement des équipes et compare les performances.

Toutes les fonctionnalités sont programmées. Le `main`
montre chaque exigence du cahier des charges (E1 à E9) dans une section titrée.

---

## Compilation et exécution

Depuis le dossier `code/` :

```bash
g++ -std=c++17 -Wall -Wextra *.cpp -o programme && ./programme
```

Ou avec le Makefile :

| Commande     | Effet                                         |
|--------------|-----------------------------------------------|
| `make`       | compile le programme                          |
| `make run`   | compile puis exécute                          |
| `make clean` | supprime les fichiers `.o`, `.d` et l'exécutable |

Prérequis : `g++` compatible C++17 (testé avec g++ 13 sous Linux).

---

## Structure du projet

```
NOM_PRENOM_R2/
├── README.md
├── diagramme_classes.puml      source PlantUML du diagramme de classes
└── code/
    ├── Makefile
    ├── main.cpp
    ├── Personne.h / .cpp        classe abstraite
    ├── Joueur.h / .cpp          + énumération Poste
    ├── Entraineur.h / .cpp
    ├── Equipe.h / .cpp
    ├── Match.h / .cpp
    ├── PerformanceMatch.h / .cpp
    ├── Championnat.h / .cpp
    └── donnees/                 fichiers lus par le programme (Phase 2)
```

---

## Les classes

| Classe             | Rôle |
|--------------------|------|
| `Personne`         | Classe **abstraite** : nom, prénom, âge, identifiant unique. |
| `Joueur`           | Hérite de `Personne` : numéro, poste, taille, statistiques de la saison. |
| `Entraineur`       | Hérite de `Personne` : expérience, bilan victoires/défaites. |
| `Equipe`           | Nom, ville, effectif (15 joueurs max), entraîneur, bilan, points. |
| `Match`            | Deux équipes, une date, un score et sa feuille de statistiques. |
| `PerformanceMatch` | Ligne de statistiques d'un joueur dans un match (minutes, points, rebonds, passes). |
| `Championnat`      | Possède toutes les personnes, équipes et matchs ; fichiers, classement, meilleurs marqueurs. |

### Relations

| Relation | Type | Justification |
|----------|------|---------------|
| `Joueur`, `Entraineur` → `Personne` | Héritage | un joueur / un entraîneur **est une** personne |
| `Championnat` ◆ `Personne`, `Equipe`, `Match` | Composition | le championnat crée et détruit ces objets |
| `Match` ◆ `PerformanceMatch` | Composition | une feuille de stats n'a pas de sens sans son match |
| `Equipe` ◇ `Joueur` (0..15) | Agrégation | un joueur existe sans l'équipe et peut être transféré |
| `Equipe` → `Entraineur` (0..1) | Association | une équipe est dirigée par un entraîneur |
| `Match` → `Equipe` (2) | Association | un match oppose deux équipes qui existent sans lui |
| `PerformanceMatch` → `Joueur` (1) | Association | la ligne concerne un joueur existant |
| `Joueur` → `Poste` (1) | Association | chaque joueur a un poste |

Le diagramme ne représente pas les accesseurs, mutateurs, destructeurs ni `operator<<`,
afin de rester lisible.

---

## Notions de POO mises en œuvre

| Exigence | Où |
|----------|----|
| Encapsulation (`private`, `protected`, `public`) | attributs privés ; `nom`/`prenom` et `verifierIntervalle` protégés dans `Personne` |
| Mutateurs qui contrôlent les valeurs | `setNumero` (0–99), `setAge`, `ajouterJoueur` (effectif plein, numéro déjà pris) — exceptions `std::invalid_argument` |
| Plusieurs constructeurs / valeurs par défaut | `PerformanceMatch` (2 constructeurs, dont un délégué) ; `Joueur`, `Entraineur` |
| Liste d'initialisation | tous les constructeurs |
| Surcharge d'opérateurs | `==` et `<` sur `Joueur`, `Equipe`, `Match`, `PerformanceMatch` ; `<<` |
| Héritage et polymorphisme | `getRole()` (virtuelle pure) et `afficher()` redéfinies avec `override`, appelées via `Personne&` |
| Pointeurs intelligents | `std::unique_ptr` dans `Championnat` |
| Attribut `static` | `Personne::compteur`, `Equipe::EFFECTIF_MAX` |
| Fichiers texte | `chargerDonnees`, `sauvegarderClassement` (Phase 2) |

---

## Format des fichiers de données (`code/donnees/`)

Une ligne par enregistrement, champs séparés par `;`. Les lignes commençant par `#` sont des commentaires.

| Fichier           | Format |
|-------------------|--------|
| `equipes.txt`     | `nom;ville` |
| `entraineurs.txt` | `equipe;nom;prenom;age;anneesExperience` |
| `joueurs.txt`     | `equipe;nom;prenom;age;numero;poste;taille` |
| `matchs.txt`      | `MATCH;date;equipeDomicile;equipeExterieur;scoreDomicile;scoreExterieur` suivie de lignes `PERF;equipe;numero;minutes;points;rebonds;passes` |

Postes acceptés : `Meneur`, `Arriere`, `Ailier`, `AilierFort`, `Pivot`. Dates au format `AAAA-MM-JJ`.

---

## Fonctionnalités 

- Chargement de `donnees/` : 4 équipes, 4 entraîneurs, 20 joueurs, 6 matchs avec feuilles de stats.
- Enregistrement des résultats : bilans des équipes et des entraîneurs, totaux des joueurs.
- Contrôles : pas de match nul, score égal au total de la feuille de stats, joueur appartenant à l'une des deux équipes.
- Classement des équipes, meilleurs marqueurs, MVP de chaque match, comparaison de deux joueurs.
- Transfert d'un joueur (agrégation) et sauvegarde du classement dans `donnees/classement.txt`.

## Limites connues

- Un joueur ou un entraîneur pourrait être ajouté à deux équipes (multiplicité 0..1 non garantie).
- Une feuille de stats incohérente est signalée à la ligne `MATCH` suivante dans `matchs.txt`.
