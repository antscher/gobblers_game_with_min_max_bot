#include "board.h"
#include <stdexcept>
#include <iostream>
#include <qlogging.h>
#include <qdebug.h>

using namespace std;

// Constructeur par défaut
Board::Board() {
    for (int i = 0; i < NB_SIZE; ++i) {
        p1Pieces[i] = NB_INITIAL_PIECES;
        p2Pieces[i] = NB_INITIAL_PIECES;
    }
}

// Constructeur par copie
Board::Board(const Board &other) {
    *this = other;
}

// Destructeur
Board::~Board() {}

// Obtenir une cellule du plateau
Cell& Board::getCellAt(int line, int column) {
    if (line < 0 || line >= DIMENSIONS || column < 0 || column >= DIMENSIONS) {
        throw out_of_range("Indices de ligne ou de colonne hors limites.");
    }
    return state[line][column];
}

// Obtenir le joueur suivant
Player Board::nextPlayer(Player currentPlayer) const {
    return (currentPlayer == PLAYER_1) ? PLAYER_2 : PLAYER_1;
}

// Obtenir le joueur possédant une cellule
Player Board::getPlaceHolder(int line, int column) {
    Cell& cell = getCellAt(line, column);

    if (!cell.canPop()) {
        return NO_PLAYER;
    }

    return cell.peek().getOwner();
}

// Obtenir la taille de la pièce sur une cellule
Size Board::getPieceSize(int line, int column) {
    Cell& cell = getCellAt(line, column);

    if (!cell.canPop()) {
        return NONE;
    }

    return cell.peek().getSize();
}

// Obtenir le nombre de pièces restantes pour un joueur
int Board::getNbPiecesInHouse(Player checkedPlayer, Size pieceSize) {
    int* house = (checkedPlayer == PLAYER_1) ? p1Pieces : p2Pieces;
    int count = house[pieceSize];
    qDebug() << "Joueur" << checkedPlayer << "possède" << count << "pièces de taille" << pieceSize;
    return count;
}

// Placer une pièce sur le plateau
StatusEnum Board::placePiece(Player currentPlayer, Size pieceSize, int line, int column) {
    if (line < 0 || line >= DIMENSIONS || column < 0 || column >= DIMENSIONS) {
        return INVALID_ENTRY; // Entrée hors limites
    }

    int* house = (currentPlayer == PLAYER_1) ? p1Pieces : p2Pieces;
    if (house[pieceSize] <= 0) {
        return INVALID_SOURCE; // Pas assez de pièces disponibles dans la maison
    }

    if (!getCellAt(line, column).canPush(Piece(currentPlayer, pieceSize))) {
        return INVALID_TARGET; // La cellule cible n'accepte pas cette pièce
    }

    // Effectuer le placement
    getCellAt(line, column).push(Piece(currentPlayer, pieceSize));
    house[pieceSize]--; // Décrémenter la maison après placement réussi
    qDebug() << "Pièce placée avec succès : Joueur " << currentPlayer
             << ", Taille " << pieceSize << ", Position (" << line << ", " << column << ")";
    return OK;
}

// Déplacer une pièce sur le plateau
StatusEnum Board::movePiece(Player currentPlayer, int sourceLine, int sourceColumn, int targetLine, int targetColumn) {
    try {
        Cell& sourceCell = getCellAt(sourceLine, sourceColumn);
        Cell& targetCell = getCellAt(targetLine, targetColumn);

        if (!sourceCell.canPop()) {
            return INVALID_SOURCE; // Aucune pièce à déplacer
        }

        Piece piece = sourceCell.peek();

        if (piece.getOwner() != currentPlayer) {
            return INVALID_SOURCE; // La pièce ne vous appartient pas
        }

        sourceCell.pop();

        if (!targetCell.canPush(piece)) {
            sourceCell.push(piece); // Restauration de la pièce en cas d'échec
            return INVALID_TARGET;
        }

        targetCell.push(piece);
        return OK;
    } catch (const out_of_range&) {
        return INVALID_ENTRY; // Lignes ou colonnes hors limites
    }
}

// Vérifier s'il y a un gagnant
Player Board::getWinner() {
    // Vérification des lignes
    for (int i = 0; i < DIMENSIONS; ++i) {
        Player first = getPlaceHolder(i, 0);
        if (first != NO_PLAYER) {
            bool allSame = true;
            for (int j = 1; j < DIMENSIONS; ++j) {
                if (getPlaceHolder(i, j) != first) {
                    allSame = false;
                    break;
                }
            }
            if (allSame) return first;
        }
    }

    // Vérification des colonnes
    for (int j = 0; j < DIMENSIONS; ++j) {
        Player first = getPlaceHolder(0, j);
        if (first != NO_PLAYER) {
            bool allSame = true;
            for (int i = 1; i < DIMENSIONS; ++i) {
                if (getPlaceHolder(i, j) != first) {
                    allSame = false;
                    break;
                }
            }
            if (allSame) return first;
        }
    }

    // Vérification des diagonales
    Player firstDiagonal = getPlaceHolder(0, 0);
    if (firstDiagonal != NO_PLAYER) {
        bool allSame = true;
        for (int i = 1; i < DIMENSIONS; ++i) {
            if (getPlaceHolder(i, i) != firstDiagonal) {
                allSame = false;
                break;
            }
        }
        if (allSame) return firstDiagonal;
    }

    Player secondDiagonal = getPlaceHolder(0, DIMENSIONS - 1);
    if (secondDiagonal != NO_PLAYER) {
        bool allSame = true;
        for (int i = 1; i < DIMENSIONS; ++i) {
            if (getPlaceHolder(i, DIMENSIONS - 1 - i) != secondDiagonal) {
                allSame = false;
                break;
            }
        }
        if (allSame) return secondDiagonal;
    }

    return NO_PLAYER;
}

// Vérifier si un joueur peut placer une pièce
bool Board::canPlace(Player player) {
    int* house = (player == PLAYER_1) ? p1Pieces : p2Pieces;
    for (int size = SMALL; size <= LARGE; ++size) {
        if (house[size] > 0) {
            return true;
        }
    }
    return false;
}

// Vérifier si un joueur peut déplacer une pièce
bool Board::canMove(Player player) {
    for (int row = 0; row < DIMENSIONS; ++row) {
        for (int col = 0; col < DIMENSIONS; ++col) {
            if (getPlaceHolder(row, col) == player) {
                return true;
            }
        }
    }
    return false;
}

// Afficher les maisons d'un joueur
std::ostream& Board::printHouses(std::ostream& stream, Player player) {
    int* house = (player == PLAYER_1) ? p1Pieces : p2Pieces;
    for (int i = SMALL; i <= LARGE; ++i) {
        stream << house[i] << " ";
    }
    return stream;
}

// Afficher l'état du plateau
std::ostream& operator<<(std::ostream& stream, Board& board) {
    for (int i = 0; i < DIMENSIONS; ++i) {
        for (int j = 0; j < DIMENSIONS; ++j) {
            stream << "[" << board.getPieceSize(i, j) << "]";
        }
        stream << "\n";
    }
    board.printHouses(stream, PLAYER_1) << " (Player 1)\n";
    board.printHouses(stream, PLAYER_2) << " (Player 2)\n";
    return stream;
}
