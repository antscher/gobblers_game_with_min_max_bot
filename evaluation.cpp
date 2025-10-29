#include "evaluation.h"
#include <iostream>
#include <limits>
#include <vector>
#include <algorithm>


// Définition des fonctions
int evaluate( Board& board, Player botPlayer) {
    Player opponent = (botPlayer == PLAYER_1) ? PLAYER_2 : PLAYER_1;

    int score = 0;

    // 1. Contrôle des cases
    score += evaluate_control(board, botPlayer, opponent);

    // 2. Alignements partiels
    score += evaluate_alignments(board, botPlayer, opponent);

    // 3. Placement stratégique (centre, coins)
    score += evaluate_positions(board, botPlayer);

    // 4. Taille des gobelets
    score += evaluate_goblet_sizes(board, botPlayer, opponent);
    return score;

}

int evaluate_control( Board& board, Player botPlayer, Player opponent) {
    int botScore = 0;
    int opponentScore = 0;

    for (int row = 0; row < DIMENSIONS; ++row) {
        for (int col = 0; col < DIMENSIONS; ++col) {
            Player placeholder = board.getPlaceHolder(row, col);
            if (placeholder == botPlayer) {
                botScore += 5;
            } else if (placeholder == opponent) {
                opponentScore += 5;
            }
        }
    }

    return botScore - opponentScore;
}

int evaluate_alignments( Board& board, Player botPlayer, Player opponent) {
    int score = 0;

    // Vérifier lignes, colonnes et diagonales
    for (int i = 0; i < DIMENSIONS; ++i) {
        // Lignes
        score += evaluate_line({ {i, 0}, {i, 1}, {i, 2} }, board, botPlayer, opponent);

        // Colonnes
        score += evaluate_line({ {0, i}, {1, i}, {2, i} }, board, botPlayer, opponent);
    }

    // Diagonales
    score += evaluate_line({ {0, 0}, {1, 1}, {2, 2} }, board, botPlayer, opponent);
    score += evaluate_line({ {0, 2}, {1, 1}, {2, 0} }, board, botPlayer, opponent);

    return score;
}

int evaluate_line(const std::vector<std::pair<int, int>>& line,  Board& board, Player botPlayer, Player opponent) {
    int botCount = 0;
    int opponentCount = 0;

    for (auto& cell : line) {
        Player placeholder = board.getPlaceHolder(cell.first, cell.second);
        if (placeholder == botPlayer) {
            ++botCount;
        } else if (placeholder == opponent) {
            ++opponentCount;
        }
    }

    int score = 0;
    if (botCount == 2) score += 10; // Menace d'alignement
    if (opponentCount == 2) score -= 10; // Danger
    if (botCount == 3) score += 50; // Alignement complet
    if (opponentCount == 3) score -= 50;

    return score;
}


int evaluate_positions( Board& board, Player botPlayer) {
    int score = 0;

    // Centre
    if (board.getPlaceHolder(1, 1) == botPlayer) score += 8;

    // Coins
    std::vector<std::pair<int, int>> corners = { {0, 0}, {0, 2}, {2, 0}, {2, 2} };
    for (auto& corner : corners) {
        if (board.getPlaceHolder(corner.first, corner.second) == botPlayer) score += 4;
    }

    return score;
}

int evaluate_goblet_sizes(Board& board, Player botPlayer, Player opponent) {
    int score = 0;

    for (int row = 0; row < DIMENSIONS; ++row) {
        for (int col = 0; col < DIMENSIONS; ++col) {
            Player placeholder = board.getPlaceHolder(row, col);
            if (placeholder == botPlayer) {
                Size pieceSize = board.getPieceSize(row, col);
                if (board.getNbPiecesInHouse(opponent, (Size)(pieceSize + 1)) > 0) {
                    score -= 3; // Gobelet vulnérable
                } else {
                    score += 3; // Gobelet protégé
                }
            }
        }
    }

    return score;
}


// Fonction Minimax
int minimax(Board& board, int depth, Player currentPlayer, Player botPlayer, bool maximizingPlayer) {
    Player winner = board.getWinner();
    if (winner == botPlayer) return 1000*(depth+1);
    if ((winner  !=botPlayer) && (winner != NO_PLAYER)) return -1000*(depth+1);
    if (depth == 0) return evaluate(board, botPlayer);

    int bestScore = maximizingPlayer ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();
    // Parcourir toutes les possibilités de placement et déplacement
    for (int row = 0; row < DIMENSIONS; ++row) {
        for (int col = 0; col < DIMENSIONS; ++col) {
            for (int size = SMALL; size <= LARGE; ++size) {
                // Essayer tous les placements possibles
                if (board.getNbPiecesInHouse(botPlayer, static_cast<Size>(size)) > 0) {
                    Board simulatedBoard = Board(board);
                    if (simulatedBoard.placePiece(currentPlayer, static_cast<Size>(size), row, col) == OK) {
                        int score = minimax(simulatedBoard, depth - 1, simulatedBoard.nextPlayer(currentPlayer), botPlayer, maximizingPlayer==false);
                        if (maximizingPlayer) {
                            bestScore = std::max(bestScore, score);
                        } else {
                            bestScore = std::min(bestScore,score);
                        }
                    }
                }
            }
            // Essayer tous les déplacements possibles
            for (int sourceRow = 0; sourceRow < DIMENSIONS; ++sourceRow) {
                for (int sourceCol = 0; sourceCol < DIMENSIONS; ++sourceCol) {
                    if (board.getPlaceHolder(sourceRow, sourceCol) == currentPlayer) {
                        Board simulatedBoard = Board(board);
                        if (simulatedBoard.movePiece(currentPlayer, sourceRow, sourceCol, row, col) == OK) {
                            int score = minimax(simulatedBoard, depth - 1, simulatedBoard.nextPlayer(currentPlayer), botPlayer, maximizingPlayer==false);
                            if (maximizingPlayer) {
                                bestScore = std::max(bestScore, score);
                            } else {
                                bestScore = std::min(bestScore,score);
                            }
                        }
                    }
                }
            }
        }
    }
    return bestScore;
}



// Fonction pour trouver le meilleur coup
Move getBestMove(Board board, Player botPlayer, int depth) {
    int bestScore = std::numeric_limits<int>::min();
    Move bestMove = { -1, -1, -1, -1, SMALL, true }; // Initialisation à un coup invalide

    // Parcourir toutes les possibilités de placement et déplacement
    for (int row = 0; row < DIMENSIONS; ++row) {
        for (int col = 0; col < DIMENSIONS; ++col) {
            for (int size = SMALL; size <= LARGE; ++size) {
                // Essayer tous les placements possibles
                if (board.getNbPiecesInHouse(botPlayer, (Size)size) > 0) {
                    Board simulatedBoard = board;
                    if (simulatedBoard.placePiece(botPlayer, (Size)size, row, col) == OK) {
                        int score = minimax(simulatedBoard, depth - 1, simulatedBoard.nextPlayer(botPlayer), botPlayer, false);
                        if (score > bestScore) {
                            bestScore = score;
                            bestMove = { -1, -1, row, col, static_cast<Size>(size), true };
                        }
                    }
                }
                // Essayer tous les déplacements possibles
                for (int sourceRow = 0; sourceRow < DIMENSIONS; ++sourceRow) {
                    for (int sourceCol = 0; sourceCol < DIMENSIONS; ++sourceCol) {
                        if (board.getPlaceHolder(sourceRow, sourceCol) == botPlayer) {
                            Board simulatedBoard = board;
                            if (simulatedBoard.movePiece(botPlayer, sourceRow, sourceCol, row, col) == OK) {
                                int score = minimax(simulatedBoard, depth - 1, simulatedBoard.nextPlayer(botPlayer), botPlayer, false);
                                if (score > bestScore) {
                                    bestScore = score;
                                    bestMove = { sourceRow, sourceCol, row, col, SMALL, false };

                                }
                            }
                        }
                    }
                }
            }
        }
    }
    std::cout << "Best score of MinMax : " << bestScore << std::endl;
    return bestMove;
}

bool playBotMinMax(Board* board, Player botPlayer, int depth) {
    Move bestMove = getBestMove(Board(*board), botPlayer, depth);

    if (bestMove.isPlacement) {
        // Placer une nouvelle pièce
        if (board->placePiece(botPlayer, bestMove.pieceSize, bestMove.targetRow, bestMove.targetCol) == OK) {
            return true; // Succès
        }
    } else {
        // Déplacer une pièce existante
        if (board->movePiece(botPlayer, bestMove.sourceRow, bestMove.sourceCol, bestMove.targetRow, bestMove.targetCol) == OK) {
            return true; // Succès
        }
    }

    // Aucun coup valide trouvé
    return false;
}
