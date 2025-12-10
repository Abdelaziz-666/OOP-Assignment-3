// Ultimate_TTT.h
#ifndef ULTIMATE_TTT_H
#define ULTIMATE_TTT_H

#include "BoardGame_Classes.h"
#include <vector>
#include <algorithm>
#include <iostream>
// ================= COLORS =================
#define RESET   "\033[0m"
#define RED     "\033[31m"  // For Player X
#define BLUE    "\033[34m"  // For Player O
#define YELLOW  "\033[33m"  // For Warnings / Info
#define GREEN   "\033[32m"  // For Success
#define GRAY    "\033[90m"  // For Grid Lines
using namespace std;

/**
 * @class Ultimate_Board
 * @brief Represents the 9x9 Ultimate Tic-Tac-Toe board with 3x3 mini-boards inside.
 */
class Ultimate_Board : public Board<char> {
public:
    /**
     * @brief Constructs an empty Ultimate Tic-Tac-Toe board.
     */
    Ultimate_Board();

    /**
     * @brief Updates the board with a player's move.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the specified player has won the game.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the specified player has lost the game.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the game ended in a draw.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Validates a move and returns a code describing status.
     * @return 0=Valid, 1=Out of Bounds, 2=Occupied, 3=Wrong Mini-Board, 4=Closed Board
     */
    int validate_move(int x, int y);

    /**
     * @brief Returns the next mini-board (row,col) where the next player must play.
     */
    pair<int, int> get_next_active_board() const { return { next_active_row, next_active_col }; }

    /**
     * @brief Returns the symbol of the winner ('X' or 'O'), or ' ' if no winner.
     */
    char get_winner_symbol();

    /**
     * @brief Helper to get status of a specific mini-board (' ', 'X', 'O', 'D').
     */
    char get_mini_board_status(int r, int c) const {
        return mini_board_status[r][c];
    }

private:
    char mini_board_status[3][3]; ///< Tracks status of each mini-board
    int next_active_row;          ///< Row of mini-board where next move must occur
    int next_active_col;          ///< Column of mini-board where next move must occur

    /**
     * @brief Checks if a mini-board has a winner.
     */
    char check_mini_board_win(int mini_r, int mini_c);
};

/**
 * @class Ultimate_UI
 * @brief User Interface for Ultimate Tic-Tac-Toe.
 */
class Ultimate_UI : public UI<char> {
public:
    Ultimate_UI() : UI<char>(string(YELLOW) + "Welcome to Ultimate Tic-Tac-Toe" + RESET, 9) {}

    Move<char>* get_move(Player<char>* player) override;

    // Note: Passed string& to match definition in CPP
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Standard override required by base class (prints basic grid).
     */
    void display_board_matrix(const vector<vector<char>>& matrix) const override;

    /**
     * @brief Custom display that visualizes Won/Closed mini-boards with colors.
     */
    void print_ultimate_board(Ultimate_Board& u_board);
};

void playUltimateTTT();

#endif
