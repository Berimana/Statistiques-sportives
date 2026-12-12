# Statistiques de basketball — Projet POO en C++

Application de gestion d'un championnat de basketball : équipes, joueurs, entraîneurs,
matchs et feuilles de statistiques. Elle calcule les moyennes des joueurs, établit le
classement des équipes et compare les performances.

**État actuel : Phase 1 (conception).** Toutes les classes sont déclarées et compilent ;
les constructeurs, accesseurs et mutateurs sont implémentés. Les méthodes marquées
`// TODO Phase 2` seront programmées lors de la phase 2.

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

## Prévu pour la Phase 2

- Enregistrement des résultats : mise à jour des équipes, entraîneurs et joueurs.
- Lecture des fichiers de `donnees/` et sauvegarde du classement.
- Classement des équipes et meilleurs marqueurs avec `std::sort`.
- Respect des multiplicités 0..1 : un joueur ou un entraîneur dans une seule équipe (transferts).
