/**
 * @file TTT_4X4.h
 * @brief Header file for the 4x4 Moving Tic-Tac-Toe game.
 *
 * This file declares the classes required for a 4x4 grid Tic-Tac-Toe variant.
 * In this game, players start with a fixed set of tokens and must move them
 * to adjacent empty cells to form a winning line.
 */

#pragma once
#include <iostream>
#include <vector>
#include "BoardGame_Classes.h"

 // ANSI Color Codes for Console Output
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

using namespace std;

// =================== TTT4_Board ===================

/**
 * @class TTT4_Board
 * @brief Represents the game board for 4x4 Moving Tic-Tac-Toe.
 *
 * This class inherits from the generic Board class. It manages a 4x4 grid
 * where tokens are pre-placed and moved. It handles move validation (adjacency),
 * win detection (lines of 3), and board updates.
 */
class TTT4_Board : public Board<char> {
public:
    /**
     * @brief Symbol representing an empty cell on the board.
     */
    static const char blank_symbol = '.';

    /**
     * @brief Constructs the 4x4 board.
     *
     * Initializes the grid size to 4x4 and calls `init_start_positions()`
     * to set up the initial tokens for both players.
     */
    TTT4_Board();

    /**
     * @brief Moves a token from a source cell to a destination cell.
     *
     * This function implements the core mechanic of the game: moving an existing
     * token to an adjacent empty spot.
     *
     * @param from_x Source row index.
     * @param from_y Source column index.
     * @param to_x Destination row index.
     * @param to_y Destination column index.
     * @param symbol The symbol of the player attempting the move.
     * @return true If the move is valid (adjacent, correct owner, empty destination).
     * @return false Otherwise.
     */
    bool move_token(int from_x, int from_y, int to_x, int to_y, char symbol);

    /**
     * @brief Updates the board state based on a Move object.
     *
     * Acts as a wrapper for `move_token`. Since the generic `Move` class only
     * holds destination coordinates, this function relies on global variables
     * (`g_from_x`, `g_from_y`) to know where the piece is moving *from*.
     *
     * @param move Pointer to the Move object containing destination coordinates.
     * @return true If the board update was successful.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if a player has won.
     *
     * Scans the board for any horizontal, vertical, or diagonal line of 3 matching symbols.
     *
     * @param player Pointer to the player to check.
     * @return true If the player has a winning configuration.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if a player has lost.
     * @note Not actively used in this game variant (always returns false).
     * @param player Pointer to the player.
     * @return false Always.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the game is a draw.
     *
     * In this variant, a draw is defined as having no empty cells left.
     *
     * @param player Pointer to the player.
     * @return true If the board is completely full.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over.
     *
     * @param player Pointer to the player.
     * @return true If there is a winner or a draw condition.
     */
    bool game_is_over(Player<char>* player) override;

private:
    /**
     * @brief Helper function to set initial token positions.
     *
     * Places 'X' and 'O' tokens on the top and bottom rows at the start of the game.
     */
    void init_start_positions();
};

// =================== TTT4_UI ===================

/**
 * @class TTT4_UI
 * @brief Manages the User Interface for 4x4 Moving Tic-Tac-Toe.
 *
 * Handles console input/output, including rendering the colorful board,
 * processing player moves (parsing coordinates), and creating player instances.
 */
class TTT4_UI : public UI<char> {
public:
    /**
     * @brief Constructs the UI object.
     * Displays the welcome title.
     */
    TTT4_UI();

    /**
     * @brief Obtains a move from the player.
     *
     * - **Human**: Prompts for `from` (x, y) and `to` (x, y) coordinates.
     * - **AI**: Calls the Minimax algorithm to calculate the optimal move.
     *
     * @param player Pointer to the player whose turn it is.
     * @return Move<char>* Pointer to the generated move object.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Creates a new player.
     *
     * @param name Name of the player.
     * @param symbol Symbol for the player ('X' or 'O').
     * @param type PlayerType (HUMAN or COMPUTER).
     * @return Player<char>* Pointer to the newly allocated Player object.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Renders the 4x4 board to the console.
     *
     * formatting includes grid lines, row/column indices, and colored player tokens.
     *
     * @param matrix The 2D vector representing the board state.
     */
    void display_board_matrix(const vector<vector<char>>& matrix) const override;
};

// =================== Game Launcher ===================

/**
 * @brief Entry point to configure and start the 4x4 game.
 *
 * Initializes the board and UI, sets up players, and runs the main game loop.
 */
void playTTT4x4();