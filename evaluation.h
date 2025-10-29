#ifndef EVALUATION_H
#define EVALUATION_H

#include "board.h"
#include <vector>

// Structure pour représenter un coup possible
struct Move {
    int sourceRow;
    int sourceCol;
    int targetRow;
    int targetCol;
    Size pieceSize;
    bool isPlacement; // True si on place une nouvelle pièce, False si on déplace une pièce
};

int evaluate( Board& board, Player botPlayer);
int evaluate_control( Board& board, Player botPlayer, Player opponent);
int evaluate_alignments( Board& board, Player botPlayer, Player opponent);
int evaluate_positions( Board& board, Player botPlayer);
int evaluate_goblet_sizes( Board& board, Player botPlayer, Player opponent);
int evaluate_line(const std::vector<std::pair<int, int>>& line,  Board& board, Player botPlayer, Player opponent);
int minimax(Board& board, int depth, Player currentPlayer, Player botPlayer, bool maximizingPlayer);
Move getBestMove(Board& board, Player botPlayer, int depth);
bool playBotMinMax(Board* board, Player botPlayer, int depth);

#endif // EVALUATION_H
