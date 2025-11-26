#pragma once
#include "BoardGame_Classes.h"
#include <vector>
#include <string>

// ====== Board for Numerical Tic-Tac-Toe ======
// Inherits the generic Board<int> class
class NumTicTacToeBoard : public Board<int> {
public:
    NumTicTacToeBoard(); // constructor, initializes board

    // ====== Overriding abstract methods from Board<int> ======
    bool update_board(Move<int>* move) override;   // place a number on board
    bool is_win(Player<int>* player) override;    // check if player wins (sum 15 in a line)
    bool is_lose(Player<int>* player) override;   // not used here, always false
    bool is_draw(Player<int>* player) override;   // check if board full and no winner
    bool game_is_over(Player<int>* player) override; // true if win or draw

private:
    std::vector<int> used_numbers; // track numbers already played (encapsulation)
};

// ====== Player for Numerical Tic-Tac-Toe ======
// Inherits generic Player<int>
class NumPlayer : public Player<int> {
public:
    NumPlayer(std::string n, const std::vector<int>& nums, Board<int>* b); // constructor

    std::vector<int>& get_allowed_numbers(); // expose allowed numbers to UI

private:
    std::vector<int> allowed_numbers; // numbers this player can play (encapsulation)
};

// ====== UI for Numerical Tic-Tac-Toe ======
// Inherits generic UI<int>
class NumTicTacToeUI : public UI<int> {
public:
    NumTicTacToeUI(); // constructor

    Move<int>* get_move(Player<int>* player) override; // ask human or AI for move
    Player<int>* create_player(std::string& name, int symbol, PlayerType type) override; // create a player
};

// ====== Function to start game ======
void playNumericalTTT();
