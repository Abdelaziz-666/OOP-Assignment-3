#pragma once
#include <iostream>
#include <vector>
#include "BoardGame_Classes.h"
using namespace std;

// =================== ObstaclesTTT_Board ===================
// Derived class from abstract Board<char> for 6x6 Tic-Tac-Toe with obstacles
class ObstaclesTTT_Board : public Board<char> {
public:
    // Symbols for empty cells and obstacles
    static const char empty_symbol;
    static const char obstacle_symbol;

    // Constructor initializes board and optionally sets up random seed
    ObstaclesTTT_Board();

    // Override base class virtual functions for game logic
    bool update_board(Move<char>* move) override;    // Places a symbol if valid; adds obstacles every 2 moves
    bool is_win(Player<char>* player) override;      // Checks 4-in-a-row horizontally, vertically, diagonally
    bool is_lose(Player<char>* player) override;     // Not used, returns false
    bool is_draw(Player<char>* player) override;     // Board full without winner
    bool game_is_over(Player<char>* player) override;// Combines win/draw checks

    // Add obstacles to the board randomly
    void add_obstacles(int count = 2);

private:
    // Helper functions
    bool in_bounds(int x, int y) const;  // Checks if coordinates are within board limits
    bool has_empty_cell() const;         // Checks if any empty cells remain
};

// =================== ObstaclesTTT_UI ===================
// Derived class from abstract UI<char> for handling user/computer input
class ObstaclesTTT_UI : public UI<char> {
public:
    ObstaclesTTT_UI();                                      // Constructor prints welcome message
    Move<char>* get_move(Player<char>* player) override;    // Returns move from human input or random computer choice
    Player<char>* create_player(string& name, char symbol, PlayerType type) override; // Creates Player object
};

// =================== Game Launcher ===================
// Function to setup and run the Obstacles Tic-Tac-Toe game
void playObstaclesTTT();
