#include "joueur.h"
#include <limits>
#include <qdebug.h>
#include <qlogging.h>

// Constructeur
Joueur::Joueur(Player current_player, Board* board_game,int robot) : player(current_player), game(board_game),robot(robot) {}

// Fonction pour saisir un entier dans un intervalle donne
int Joueur::saisirInt(int min, int max) {
    int saisie;
    while (true) {
        std::cin >> saisie;
        if (std::cin.fail() || saisie < min || saisie > max) {
            std::cin.clear(); // Reinitialiser le flux d'entree
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignorer les entrées restantes
            std::cout << "Mauvais format d'entier, recommencez : \n";
        } else {
            return saisie;
        }
    }
}

// Fonction pour afficher un message d'erreur en fonction de StatusEnum
void Joueur::messageErreur(StatusEnum status) {
    switch (status) {
    case INVALID_SOURCE:
        std::cout << "There is no piece in this place.\n";
        break;
    case INVALID_TARGET:
        std::cout << "The piece is too small to be put here.\n";
        break;
    case INVALID_ENTRY:
        std::cout << "The coordinates of the target are incorrect.\n";
        break;
    case INVALID_OWNER:
        std::cout << "This is not your piece.\n";
        break;
    case ECHEC_TENTATIVES:
        std::cout << "The random bot dont find a move\n";
        break;
    default:
        break; // Pas d'erreur
    }
}

// Demander un placement de piece
bool Joueur::askPlacement() {    
    while (true) {
        // Demander la taille de la piece
        std::cout << "Quelle est la taille de la piece ? (0 = Petit, 1 = Moyen, 2 = Grand, 3 = Retour)\n";
        int size_choice = saisirInt(0, 3);
        if (size_choice == 3) return false; // Retour

        Size piece_size = static_cast<Size>(size_choice);

        // Demander les coordonnees de placement
        std::cout << "Entrez la ligne (0, 1 ou 2) : ";
        int line = saisirInt(0, 2);

        std::cout << "Entrez la colonne (0, 1 ou 2) : ";
        int column = saisirInt(0, 2);

        // Placer la piece et gerer le resultat
        StatusEnum status = game->placePiece(player, piece_size, line, column);
        if (status == OK) return true; // Placement reussi
        messageErreur(status); // Afficher le message d'erreur
    }
}

// Demander un mouvement de piece
bool Joueur::askMove() {
    while (true) {
        // Demander les coordonnees de destination
        std::cout << "Entrez la ligne cible (0, 1 ou 2) et 3 pour retour : ";
        int target_line = saisirInt(0, 3);
        if (target_line == 3) return false; // Retour

        std::cout << "Entrez la colonne cible (0, 1 ou 2) : ";
        int target_column = saisirInt(0, 2);

        // Demander les coordonnees d'origine
        std::cout << "Entrez la ligne d'origine (0, 1 ou 2) : ";
        int source_line = saisirInt(0, 2);

        std::cout << "Entrez la colonne d'origine (0, 1 ou 2) : ";
        int source_column = saisirInt(0, 2);

        // Effectuer le mouvement et gerer le resultat
        StatusEnum status = game->movePiece(this->player,source_line, source_column, target_line, target_column);
        if (status == OK) return true; // Mouvement reussi
        messageErreur(status); // Afficher le message d'erreur
    }
}

Player Joueur::getPlayer() {
    return this->player;
}

void Joueur::nextPlayer(){
    if(this->player==PLAYER_1){
        this->player=PLAYER_2;
    }
    else{
        this->player=PLAYER_1;
        }

}

void Joueur::setRobot(){
    this->robot=this->saisirInt(0,3);
}

bool Joueur::bot_random() {
    srand(time(NULL)); // Initialiser le générateur de nombres aléatoires
    int count = 0;

    // Essayer jusqu'à 2000 fois
    while (count < 2000) {
        int randomChoice = rand() % 2;
        if (randomChoice == 0) {
            // Tentative de placement
            if (game->placePiece(player, static_cast<Size>(rand() % 3), rand() % DIMENSIONS, rand() % DIMENSIONS) == OK) {
                return true; // Succès
            }
        } else {
            // Tentative de déplacement
            if (game->movePiece(player, rand() % DIMENSIONS, rand() % DIMENSIONS, rand() % DIMENSIONS, rand() % DIMENSIONS) == OK) {
                return true; // Succès
            }
        }
        count++;
    }

    // Après 2000 essais, si rien n'a fonctionné, retourner false
    messageErreur(ECHEC_TENTATIVES);
    return false;
}



bool Joueur::tour_robot(){
    if (this->player==PLAYER_2){
        if(robot!=0){
            return true;
        }
    }
    return false;
}

bool Joueur::botPlay() {
    if (robot == 1) {
        return bot_random(); // Retourne true si le bot aléatoire réussit
    }
    if (robot == 2) {
        return playBotMinMax(this->game, this->player, 2); // Niveau de difficulté 1
    }

    return playBotMinMax(this->game, this->player, 3); // Niveau de difficulté 3
}


