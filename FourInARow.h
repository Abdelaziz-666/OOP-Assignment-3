/**
 * @file FourInARow.h
 * @brief Header file for the Four-in-a-Row (Connect 4) game.
 * @details Implements a 6x7 board where players drop pieces into columns.
 * The game features gravity logic and a smart AI using Minimax with Alpha-Beta Pruning.
 */

#ifndef FOUR_IN_A_ROW_H
#define FOUR_IN_A_ROW_H

#include "BoardGame_Classes.h"
#include <vector>
#include <iostream>

using namespace std;

// ANSI Color Codes for UI
#define RESET   "\033[0m"
#define RED     "\033[31m"      // Player X
#define BLUE    "\033[34m"      // Player O
#define GREEN_BG "\033[42m"     // Winning Highlight
#define YELLOW  "\033[33m"      // Info/Warnings
#define BOLD    "\033[1m"

/**
 * @class FourInARow_Board
 * @brief Represents the 6x7 grid for Four-in-a-Row.
 * @details Handles the gravity logic (pieces falling to the bottom) and win checking in 4 directions.
 */
class FourInARow_Board : public Board<char> {
public:
    /**
     * @brief Stores coordinates of the 4 winning pieces to highlight them.
     */
    vector<pair<int, int>> winning_cells;

    /**
     * @brief Constructor. Initializes a 6x7 empty board.
     */
    FourInARow_Board();

    /**
     * @brief Destructor.
     */
    ~FourInARow_Board() override;

    /**
     * @brief Drops a piece into a specific column.
     * @details Finds the lowest available row in the chosen column (Gravity logic).
     * @param move Pointer to the move object containing the column index (y).
     * @return true if the move is valid and executed, false if column is full.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player has 4 connected pieces.
     * @details Scans Horizontal, Vertical, and both Diagonal directions.
     * @param player Pointer to the player to check.
     * @return true if a winning line is found.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the player has lost.
     * @return Always false (Game relies on is_win).
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks for a draw.
     * @return true if the board is full and no one won.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over (Win or Draw).
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Helper to find the first empty row from the bottom in a column.
     * @param col The column index.
     * @return Row index if available, -1 if column is full.
     */
    int get_available_row(int col) const;
};

/**
 * @class FourInARow_UI
 * @brief Handles Input/Output for Four-in-a-Row.
 * @details Includes the AI logic (Minimax + Alpha-Beta Pruning) and colored board display.
 */
class FourInARow_UI : public UI<char> {
public:
    FourInARow_UI();

    /**
     * @brief Overrides the standard display to support colors.
     */
    void display_board_matrix(const vector<vector<char>>& matrix) const override;

    /**
     * @brief Specialized display function with winning cell highlighting.
     * @param matrix The board state.
     * @param winning_cells Vector of coordinates to highlight in green.
     */
    void display_colored_board(const vector<vector<char>>& matrix, const vector<pair<int, int>>& winning_cells) const;

    /**
     * @brief Gets the player's move.
     * @details For Human: Asks for column index. For AI: Calculates best column using Alpha-Beta Pruning.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Factory method to create players.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

private:
    /**
     * @brief Minimax algorithm with Alpha-Beta Pruning.
     * @param board Current board state.
     * @param depth Search depth.
     * @param isMaximizing True for AI turn.
     * @param cpuSymbol AI's symbol.
     * @param humanSymbol Opponent's symbol.
     * @param alpha Best value for Maximizer found so far.
     * @param beta Best value for Minimizer found so far.
     * @return Evaluated score.
     */
    int minimax(FourInARow_Board& board, int depth, bool isMaximizing, char cpuSymbol, char humanSymbol, int alpha, int beta);

    /**
     * @brief Heuristic evaluation function.
     * @details Prioritizes center columns and counts 2-in-a-row and 3-in-a-row opportunities.
     */
    int evaluate_board(FourInARow_Board& board, char symbol);

    /**
     * @brief Helper to count consecutive pieces in all directions.
     */
    int count_sequences(const vector<vector<char>>& b, char symbol, int length);
};

/**
 * @brief Main function to run the Four-in-a-Row game loop.
 */
void playFourInARow();

#endif