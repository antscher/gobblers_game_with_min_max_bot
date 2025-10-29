# README - Application de Jeu avec Interface Graphique et Bot

## Description
Cette application propose un jeu interactif avec une interface graphique intuitive. Elle permet à deux joueurs humains de jouer l'un contre l'autre ou à un joueur de se mesurer à un bot contrôlé par une IA. L'application est construite en utilisant **Qt** pour la gestion de l'interface graphique.

## Fonctionnalités

### Interface Graphique (Développé par Raphaël Temps)
L'interface est divisée en plusieurs sections :

1. **Plateau de Jeu** :
   - Grille dynamique dont la taille s'adapte à la fenêtre.
   - Chaque case est un bouton sur lequel le joueur peut cliquer pour placer ou déplacer une pièce.
   - Les cases sont carrées et conservent leur aspect quelles que soient les dimensions de la fenêtre.
   - Les cases affichent des symboles pour représenter les pièces des joueurs (par exemple, `x`, `X`, `#` pour le Joueur 1 et `o`, `O`, `@` pour le Joueur 2).

2. **Informations sur les Joueurs** :
   - Chaque joueur a une « maison » affichant les pièces disponibles.
   - Les maisons sont mises à jour dynamiquement en fonction des actions des joueurs.

3. **Actions Disponibles** :
   - Bouton « Placer une pièce » pour ajouter une pièce au plateau.
   - Bouton « Déplacer une pièce » pour choisir et déplacer une pièce sur le plateau.
   - Bouton « Nouvelle Partie » pour réinitialiser le jeu.

4. **Statut du Jeu** :
   - Une étiquette affiche le statut actuel du jeu (par exemple, « Joueur 1 : À vous de jouer ! » ou « L'ordinateur joue... »).

### Modes de Jeu
1. **Mode Humain vs Humain** :
   - Deux joueurs humains peuvent jouer l'un contre l'autre sur le même ordinateur.

2. **Mode Humain vs Bot** :
   - Un joueur humain peut jouer contre une IA.
   - Différents niveaux de difficulté sont disponibles pour le bot :
     - **Facile** : Le bot joue de manière aléatoire.
     - **Moyen** : Le bot utilise un algorithme Minimax avec une profondeur limitée à 2.
     - **Difficile** : Le bot utilise un algorithme Minimax avec une profondeur limitée à 3.

### Fonctionnalités Dynamiques (En commun)
- **Redimensionnement Dynamique** :
   - Le plateau et tous les widgets de l'interface s'adaptent automatiquement à la taille de la fenêtre.
   - La taille des caractères s'ajuste à la taille des boutons et à la taille globale de la fenêtre.

- **Gestion des Événements** :
   - Les clics sur les boutons du plateau sont connectés à des fonctions qui gèrent le placement ou le déplacement des pièces.

### Bot (IA) (Développé par Antoine Scherpereel)
Le bot utilise un système basé sur l'algorithme Minimax pour évaluer les meilleurs coups. Voici un résumé de son fonctionnement :

1. **Difficulté Facile** :
   - Le bot choisit ses coups de manière totalement aléatoire, sans stratégie précise.

2. **Difficulté Moyenne** :
   - Le bot évalue les coups possibles à une profondeur de 2 en utilisant l'algorithme Minimax.
   - Prend en compte les gains potentiels et les risques immédiats. 
   - Il evalue la position finale par un score qu'il cherche à maximiser ou minimiser selon le joueur actuel

3. **Difficulté Difficile** :
   - Utilise une profondeur de 3 pour explorer plus de possibilités et prévoir plusieurs coups à l'avance.
   - Optimise son jeu en fonction de l'état actuel du plateau.

## Instructions pour l'Utilisation
1. Lancez l'application.
2. Cliquez sur « Nouvelle Partie » pour démarrer le jeu
3. Choisissez un mode de jeu : Humain vs Humain ou Humain vs Bot.
4. Si vous jouez contre le bot, sélectionnez un niveau de difficulté.
5. Jouez en cliquant sur les cases du plateau pour placer ou déplacer vos pièces.
6. Cliquez sur « Nouvelle Partie » pour redémarrer le jeu à tout moment.

## Installation et Compilation
1. Ouvrez le projet dans Qt Creator. (ou créer un projet QT APP (avec widgets) C++ avec les .cpp et .h)
2. Compilez le projet.

## Auteur
Développé par Antoine Scherpereel et Raphaël Temps

