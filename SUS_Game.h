#pragma once
#include "BoardGame_Classes.h"
#include <vector>
#include <string>
#include <map>

// ==================== SUSBoard ====================
// Custom board for the "S-U-S" game.
// Inherits from generic Board<char>.
class SUSBoard : public Board<char> {
public:
    SUSBoard(); // Constructor: initializes a 3x3 grid and scores.

    // Update the board with a move. Returns true if valid.
    bool update_board(Move<char>* move) override;

    // Game status checks for a given player.
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override;
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;

    // Returns the current score of a player symbol ('S' or 'U').
    int get_score_for(char symbol) const;

private:
    std::map<char, int> scores; // Tracks points for 'S' and 'U'.

    // Helper: counts how many "S-U-S" sequences involve cell (x, y).
    int count_SUS_involving_cell(int x, int y) const;

    // Helper inline functions
    inline int idx(int r, int c) const { return r * columns + c; } // Convert 2D index to 1D
    inline bool in_bounds(int r, int c) const { return r >= 0 && r < rows && c >= 0 && c < columns; }
};

// ==================== SUSPlayer ====================
// Represents a player for the "S-U-S" game.
class SUSPlayer : public Player<char> {
public:
    SUSPlayer(const std::string& n, char symbol, Board<char>* b);
    // Default constructor: assumes human player and sets board pointer.

    SUSPlayer(const std::string& n, char symbol, Board<char>* b, PlayerType type);
    // Allows creating Human or Computer players with specific type.
};

// ==================== SUSUI ====================
// Custom UI for the "S-U-S" game.
// Handles input, move selection, and player creation.
class SUSUI : public UI<char> {
public:
    SUSUI(); // Constructor: sets welcome message.

    // Returns a move for the given player (handles human or AI input)
    Move<char>* get_move(Player<char>* player) override;

    // Creates a new player (Human or Computer)
    Player<char>* create_player(std::string& name, char symbol, PlayerType type) override;
};

// ==================== Game Launcher ====================
// Launches and runs the full "S-U-S" game.
void playSUSGame();
