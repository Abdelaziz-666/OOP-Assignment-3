#ifndef DIAMOND_TICTACTOE_H
#define DIAMOND_TICTACTOE_H

#include "BoardGame_Classes.h"
#include <vector>
#include <algorithm>
#include <limits>
#include <iostream>

using namespace std;

// -----------------------------------------------------------------------------
// Class: Diamond_Board
// Represents the 5x5 board for Diamond Tic-Tac-Toe.
// Inherits from the framework's Board<char>.
// -----------------------------------------------------------------------------
class Diamond_Board : public Board<char> {
public:
    Diamond_Board();

    // Overridden methods (Polymorphism)
    bool update_board(Move<char>* move) override;
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override;
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;

    // Helper method for AI: Analyze board lines
    // Returns status of lines (Row, Col, Diag1, Diag2)
    void get_line_stats(char symbol, bool has_3[], bool has_4[]);
    
    // Explicit helper to modify board state for AI backtracking
    // (Allows the AI to simulate moves without validating rules every time)
    void set_cell(int x, int y, char symbol) {
        if (x >= 0 && x < rows && y >= 0 && y < columns) {
            board[x][y] = symbol;
        }
    }
    
    // Accessor for n_moves manipulation (needed for backtracking state)
    void decrement_moves() { n_moves--; }
    void increment_moves() { n_moves++; }

private:
    int count_consecutive(const vector<char>& line, char symbol);
};

// -----------------------------------------------------------------------------
// Class: Diamond_Player
// Smart AI Player using Minimax with Alpha-Beta Pruning.
// Inherits from Player<char>.
// -----------------------------------------------------------------------------
class Diamond_Player : public Player<char> {
public:
    Diamond_Player(string name, char symbol, PlayerType type = PlayerType::COMPUTER);
    
    // Core AI Function: Returns the best move for the current board state
    Move<char>* get_optimal_move(Board<char>* board);

private:
    // Minimax Algorithm (Backtracking)
    int minimax(Diamond_Board* board, int depth, bool is_max, int alpha, int beta, char ai_symbol, char human_symbol);
    
    // Heuristic Evaluation Function
    int evaluate_board(Diamond_Board* board, char ai_symbol, char human_symbol);
};

// -----------------------------------------------------------------------------
// Class: Diamond_UI
// Custom UI to handle Diamond game interactions.
// Inherits from UI<char>.
// -----------------------------------------------------------------------------
class Diamond_UI : public UI<char> {
public:
    Diamond_UI() : UI<char>("Welcome to Diamond Tic-Tac-Toe (5x5)", 3) {}

    // Overridden to intercept Computer turns and call Smart AI
    Move<char>* get_move(Player<char>* player) override;
    
    // Overridden to ensure Diamond_Player is created for Computer type
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
};

// -----------------------------------------------------------------------------
// Launcher Function
// entry point to run this game from main.cpp
// -----------------------------------------------------------------------------
void playDiamondTTT();

#endif // DIAMOND_TICTACTOE_H