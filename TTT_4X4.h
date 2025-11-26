#pragma once
#include <iostream>
#include <vector>
#include "BoardGame_Classes.h"
using namespace std;

// =================== TTT4_Board ===================
// Derived class from abstract Board<char> for 4x4 Tic-Tac-Toe with moving tokens
class TTT4_Board : public Board<char> {
public:
    static const char blank_symbol = '.';  // Symbol for empty cells

    TTT4_Board();  // Constructor initializes board and starting positions

    // Move a token from one cell to another (internal logic)
    bool move_token(int from_x, int from_y, int to_x, int to_y, char symbol);

    // Override abstract methods from Board<char> to implement game rules
    bool update_board(Move<char>* move) override;     // Updates board based on Move object
    bool is_win(Player<char>* player) override;       // Checks for 3-in-a-row horizontally, vertically, or diagonally
    bool is_lose(Player<char>* player) override;      // Not used in this game (returns false)
    bool is_draw(Player<char>* player) override;      // True if no blank cells left
    bool game_is_over(Player<char>* player) override; // Combines win/draw checks

private:
    void init_start_positions(); // Sets up example starting tokens on the board
};

// =================== TTT4_UI ===================
// Derived class from abstract UI<char> to handle user and computer moves
class TTT4_UI : public UI<char> {
public:
    TTT4_UI();                                           // Constructor prints welcome message
    Move<char>* get_move(Player<char>* player) override; // Returns move from human input or automatic computer move
    Player<char>* create_player(string& name, char symbol, PlayerType type) override; // Creates Player object
};

// =================== Game Launcher ===================
// Function to setup and run the 4x4 Moving Tic-Tac-Toe game
void playTTT4x4();
