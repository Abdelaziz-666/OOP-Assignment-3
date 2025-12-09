/**
 * @file PyramidTTT.h
 * @brief Header file for the Pyramid Tic-Tac-Toe game.
 *
 * This file declares the specific Board and UI classes required to play
 * Tic-Tac-Toe on a pyramid-shaped grid. It includes definitions for the
 * board's geometry, winning logic, and console-based visualization.
 */

#ifndef PYRAMID_TTT_H
#define PYRAMID_TTT_H

#include "BoardGame_Classes.h"
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>

 // ANSI Color Codes for Console UI
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"

using namespace std;

/**
 * @class PyramidTTT_Board
 * @brief Represents the game board for Pyramid Tic-Tac-Toe.
 *
 * This class inherits from the generic Board class and specializes it
 * for a 3-row pyramid structure. It manages the internal 3x5 matrix,
 * validates moves based on the pyramid shape, and checks for game states
 * (Win, Draw, Lose).
 */
class PyramidTTT_Board : public Board<char> {
public:
    /**
     * @brief Constructs an empty pyramid-shaped board.
     *
     * Initializes a 3x5 grid and clears all cells.
     */
    PyramidTTT_Board();

    /**
     * @brief attempts to update the board with a player's move.
     *
     * Validates that the move is within bounds, adheres to the pyramid shape,
     * and targets an empty cell.
     *
     * @param move Pointer to the Move object containing (x, y) coordinates and the player's symbol.
     * @return true If the move was valid and applied.
     * @return false If the move was invalid (out of bounds or cell occupied).
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the specified player has achieved a winning condition.
     *
     * Examines horizontal, vertical, and diagonal patterns specific to the pyramid.
     *
     * @param player Pointer to the player to check.
     * @return true If the player has won.
     * @return false Otherwise.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the game has ended in a draw.
     *
     * A draw occurs when the board is full (9 moves) and no winner exists.
     *
     * @param player Pointer to the player (contextual).
     * @return true If the game is a draw.
     * @return false Otherwise.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the player has lost.
     *
     * Not actively used in this game variant (usually returns false as
     * the game ends on a Win or Draw).
     *
     * @param player Pointer to the player to check.
     * @return true If the player has lost.
     * @return false Otherwise.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the game is over.
     *
     * Combines the win and draw checks.
     *
     * @param player Pointer to the player.
     * @return true If the game has ended.
     * @return false If the game is still in progress.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Validates if a specific coordinate is part of the pyramid geometry.
     *
     * Used to ensure players don't place marks in the "empty air" around the pyramid.
     *
     * @param x Row index (0-2).
     * @param y Column index (0-4).
     * @return true If the index is valid within the pyramid shape.
     * @return false If the index is outside the pyramid.
     */
    bool is_valid_index(int x, int y) const;
};

/**
 * @class PyramidTTT_UI
 * @brief Manages the User Interface for Pyramid Tic-Tac-Toe.
 *
 * Handles input/output operations, including rendering the colorful
 * pyramid board to the console and processing user or AI moves.
 */
class PyramidTTT_UI : public UI<char> {
public:
    /**
     * @brief Constructs the Pyramid Tic-Tac-Toe UI object.
     */
    PyramidTTT_UI();

    /**
     * @brief Factory method to create a new player.
     *
     * @param name The name of the player.
     * @param symbol The character symbol ('X' or 'O').
     * @param type The type of player (HUMAN or COMPUTER).
     * @return Player<char>* Pointer to the newly created player instance.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Renders the game board to the console.
     *
     * formats the 3x5 matrix into a visual pyramid structure using ASCII art
     * and ANSI colors.
     *
     * @param matrix The 2D vector representing the current state of the board.
     */
    void display_board_matrix(const vector<vector<char>>& matrix) const override;

    /**
     * @brief Obtains the next move from the player.
     *
     * If the player is Human, it prompts for input via `cin`.
     * If the player is Computer, it triggers the AI logic to calculate the move.
     *
     * @param player Pointer to the player whose turn it is.
     * @return Move<char>* Pointer to the chosen move.
     */
    Move<char>* get_move(Player<char>* player) override;
};

/**
 * @brief Entry point to start the Pyramid Tic-Tac-Toe game.
 *
 * Initializes the board and UI, sets up players, and runs the game loop.
 */
void playPyramidTTT();

#endif // PYRAMID_TTT_H