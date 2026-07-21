# Coloration de graphes par métaheuristiques

Résolution du problème de **coloration de graphes** (*graph coloring*, NP-difficile)
par trois approches complémentaires, avec comparaison des performances sur des
instances de type [DIMACS](https://mat.tepper.cmu.edu/COLOR/instances.html)
allant de quelques dizaines à un millier de sommets.

## Le problème

Colorer un graphe consiste à attribuer une couleur à chaque sommet de sorte que
deux sommets reliés par une arête n'aient jamais la même couleur. L'objectif est
d'utiliser le **minimum de couleurs possible** (le *nombre chromatique* du graphe).

C'est un problème NP-difficile : trouver la solution optimale de façon exacte
devient rapidement impraticable quand la taille du graphe augmente, ce qui en fait
un banc d'essai classique pour les métaheuristiques.

## Approches implémentées

| Méthode | Fichier | Type | Idée |
|---|---|---|---|
| **Backtracking + DSATUR** | `src/dfs.cpp` | Exacte | Recherche exhaustive avec retour arrière, guidée par le degré de saturation (DSATUR) pour l'ordre des sommets, et propagation de contraintes pour élaguer les branches sans solution le plus tôt possible. |
| **Welsh–Powell** | `src/bso.cpp` | Gloutonne | Heuristique de référence : colore les sommets par ordre de degré décroissant. Rapide mais non optimale. Sert de point de comparaison. |
| **BSO + recherche tabou** | `src/bso.cpp` | Métaheuristique | *Bee Swarm Optimization* : un essaim d'« abeilles » explore l'espace des solutions autour d'une solution de référence, combiné à une liste taboue et à un mécanisme de diversification quand la recherche stagne. |

### À propos de la métaheuristique (BSO)

L'implémentation BSO comprend plusieurs stratégies de génération de voisins :

- **flip aléatoire** — recolore des sommets au hasard ;
- **flip pondéré** — tient compte de la fréquence des couleurs pour éviter d'en
  supprimer une entièrement par accident ;
- **réparation ciblée** — identifie les sommets les plus en conflit et leur cherche
  en priorité une couleur valide (la stratégie principale utilisée dans la boucle).

La fonction de *fitness* pénalise fortement les conflits puis, à conflit nul,
minimise le nombre de couleurs — ce qui pousse la recherche vers des colorations
valides de plus en plus économes.

## Compilation

Nécessite un compilateur C++17 (g++ ou clang).

```bash
make            # compile les trois exécutables dans bin/
```

Ou manuellement :

```bash
g++ -O2 -std=c++17 src/bso.cpp -o bin/bso
g++ -O2 -std=c++17 src/dfs.cpp -o bin/dfs
g++ -O2 -std=c++17 src/bso_gridsearch.cpp -o bin/bso_gridsearch
```

## Utilisation

Les programmes lisent les instances depuis le dossier `instances/` (format CSV,
voir plus bas) et écrivent leurs journaux d'exécution ainsi que des résultats.

```bash
./bin/bso              # lance le solveur BSO
./bin/dfs              # lance le solveur exact (backtracking)
./bin/bso_gridsearch   # balaie les hyperparamètres du BSO
```

Les paramètres du BSO (nombre d'abeilles, itérations, pas de recherche locale,
chances avant diversification, nombre de flips) se règlent en tête de la fonction
`main` de `src/bso.cpp`.

## Instances de test

Le dossier `instances/` contient des graphes au format CSV : la première ligne
`p,<sommets>,<arêtes>` donne les dimensions, les lignes suivantes `u,v` listent
les arêtes.

| Instance | Sommets | Arêtes |
|---|---|---|
| `test0.csv` | petit graphe jouet | — |
| `test1.csv` | 138 | 986 |
| `test2.csv` | 500 | 62 624 |
| `test3.csv` | 1000 | 246 708 |
| `test4.csv` | 900 | 307 350 |

Le script `instances/dimacs_to_csv.py` convertit les fichiers DIMACS
(`.txt`, format `p`/`e`) vers le CSV attendu par les solveurs.

## Résultats

Colorations valides (0 conflit) obtenues par le BSO, comparées à l'heuristique
gloutonne Welsh–Powell :

| Instance | Welsh–Powell (couleurs) | BSO (couleurs) |
|---|---|---|
| `test0` (jouet) | 3 | 3 |
| `test1` (138 sommets) | 11 | 11 |

Sur `test1`, le BSO atteint la même qualité que l'heuristique gloutonne tout en
convergeant vers une coloration valide via l'exploration par essaim ; sur le petit
graphe jouet, il retrouve directement l'optimum à 3 couleurs. La recherche exacte
par backtracking confirme l'optimalité sur les petites instances mais son coût
explose sur les graphes denses de plusieurs centaines de sommets — ce qui illustre
précisément l'intérêt des approches approchées.

Un **grid search** (`bin/bso_gridsearch`) a été mené sur les hyperparamètres
(nombre d'abeilles, itérations, pas, flips) pour identifier les configurations qui
convergent le plus efficacement.

> Les colorations produites sont vérifiées par une routine `isValidCombination`
> qui garantit qu'aucune arête ne relie deux sommets de même couleur.

## Structure du dépôt

```
.
├── src/
│   ├── bso.cpp              # Welsh–Powell + BSO/tabou (solveur principal)
│   ├── dfs.cpp              # backtracking exact + DSATUR
│   └── bso_gridsearch.cpp   # balayage d'hyperparamètres du BSO
├── instances/
│   ├── test*.csv            # graphes de test
│   └── dimacs_to_csv.py     # conversion DIMACS -> CSV
├── Makefile
└── README.md
```

## Pistes d'amélioration

- Factoriser le code commun aux deux solveurs (classe `GraphColoring`, utilitaire
  de journalisation `TeeBuf`) dans un en-tête partagé.
- Exporter les résultats (couleurs, temps) sous forme de tableau exploitable pour
  générer automatiquement des graphiques de comparaison.
- Étendre la comparaison exacte/approchée sur l'ensemble des instances denses.
