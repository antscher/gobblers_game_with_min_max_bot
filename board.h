#ifndef BOARD_H
#define BOARD_H

#include "piece.h"
#include "cell.h"
#include "playerEnum.h"
#include "config.h"
#include "statusEnum.h"
#include <ostream>

class Board {
private:
    Cell state[DIMENSIONS][DIMENSIONS]; // État du plateau
    int p1Pieces[NB_SIZE];             // Pièces restantes pour le joueur 1
    int p2Pieces[NB_SIZE];             // Pièces restantes pour le joueur 2

    Cell& getCellAt(int line, int column); // Récupérer une cellule du plateau

public:
    Board();                  // Constructeur par défaut
    Board(const Board& other); // Constructeur par copie
    ~Board();                 // Destructeur

    Player nextPlayer(Player currentPlayer) const; // Obtenir le joueur suivant
    Player getPlaceHolder(int line, int column);   // Obtenir le joueur possédant une cellule
    Size getPieceSize(int line, int column);       // Obtenir la taille de la pièce sur une cellule
    int getNbPiecesInHouse(Player checkedPlayer, Size pieceSize); // Obtenir le nombre de pièces restantes pour un joueur

    StatusEnum placePiece(Player currentPlayer, Size pieceSize, int line, int column); // Placer une pièce
    StatusEnum movePiece(Player currentPlayer, int sourceLine, int sourceColumn, int targetLine, int targetColumn); // Déplacer une pièce

    Player getWinner(); // Vérifier s'il y a un gagnant
    bool canPlace(Player player); // Vérifier si un joueur peut placer une pièce
    bool canMove(Player player);  // Vérifier si un joueur peut déplacer une pièce

    std::ostream& printHouses(std::ostream& stream, Player player); // Afficher les maisons d'un joueur
    friend std::ostream& operator<<(std::ostream& stream, Board& board); // Surcharge pour afficher l'état du plateau
};

#endif // BOARD_H
