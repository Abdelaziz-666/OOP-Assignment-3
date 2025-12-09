/**
 * @file Numerical_TTT.h
 * @brief Header file for the Numerical Tic-Tac-Toe game.
 *
 * This file declares the classes required for a mathematical variation of
 * Tic-Tac-Toe where numbers are used instead of symbols. It defines the board
 * logic (checking for sums of 15), a specialized player class for holding
 * number sets, and the user interface.
 */

#pragma once
#include "BoardGame_Classes.h"
#include <vector>
#include <string>

 // =================== NumTicTacToeBoard ===================

 /**
  * @class NumTicTacToeBoard
  * @brief Represents the board for Numerical Tic-Tac-Toe.
  *
  * This class inherits from the generic Board class (templated with `int`).
  * It manages a 3x3 grid where the winning condition is having 3 numbers
  * in a line sum up to exactly 15. It also tracks which numbers have
  * already been played to prevent duplicates.
  */
class NumTicTacToeBoard : public Board<int> {
public:
    /**
     * @brief Constructs the Numerical Tic-Tac-Toe board.
     *
     * Initializes a 3x3 grid with zeros (representing empty cells) and
     * clears the record of used numbers.
     */
    NumTicTacToeBoard();

    /**
     * @brief Updates the board with a move.
     *
     * Validates that the move is within bounds, the cell is empty,
     * and the chosen number has not been used yet.
     *
     * @param move Pointer to the Move object containing coordinates and the number.
     * @return true If the move is valid and executed.
     * @return false Otherwise.
     */
    bool update_board(Move<int>* move) override;

    /**
     * @brief Checks if a player has won.
     *
     * Scans rows, columns, and diagonals to see if any line sums to 15.
     *
     * @param player Pointer to the player to check.
     * @return true If a winning sum is found.
     */
    bool is_win(Player<int>* player) override;

    /**
     * @brief Checks if a player has lost.
     * @note Not used in this variant (returns false).
     * @param player Pointer to the player.
     * @return false Always.
     */
    bool is_lose(Player<int>* player) override;

    /**
     * @brief Checks if the game is a draw.
     *
     * A draw occurs if the board is full and no line sums to 15.
     *
     * @param player Pointer to the player.
     * @return true If the game is a draw.
     */
    bool is_draw(Player<int>* player) override;

    /**
     * @brief Determines if the game is over.
     * @param player Pointer to the player.
     * @return true If there is a win or a draw.
     */
    bool game_is_over(Player<int>* player) override;

private:
    /**
     * @brief Tracks numbers that have already been placed on the board.
     * Used to ensure players don't reuse numbers.
     */
    std::vector<int> used_numbers;
};

// =================== NumPlayer ===================

/**
 * @class NumPlayer
 * @brief A specialized Player class for Numerical Tic-Tac-Toe.
 *
 * Unlike the standard Player class, `NumPlayer` manages a specific set
 * of allowed numbers (e.g., {1, 3, 5...} for Player 1).
 */
class NumPlayer : public Player<int> {
public:
    /**
     * @brief Constructs a Numerical Player.
     *
     * @param n Name of the player.
     * @param nums Vector of integers allowed for this player.
     * @param b Pointer to the board (context).
     */
    NumPlayer(std::string n, const std::vector<int>& nums, Board<int>* b);

    /**
     * @brief Retrieves the list of numbers the player can still use.
     * @return Reference to the vector of allowed numbers.
     */
    std::vector<int>& get_allowed_numbers();

private:
    /**
     * @brief Stores the list of numbers available to this player.
     * Elements are removed from this list as moves are made.
     */
    std::vector<int> allowed_numbers;
};

// =================== NumTicTacToeUI ===================

/**
 * @class NumTicTacToeUI
 * @brief Manages the User Interface for Numerical Tic-Tac-Toe.
 *
 * Handles displaying the board (integers) and inputs. It uses logic
 * specific to `NumPlayer` to display available numbers to the user.
 */
class NumTicTacToeUI : public UI<int> {
public:
    /**
     * @brief Constructs the UI object.
     * Sets the game title.
     */
    NumTicTacToeUI();

    /**
     * @brief Obtains a move from the player.
     *
     * Prompts the user for coordinates AND a number from their allowed list.
     * If AI, it selects a number automatically.
     *
     * @param player Pointer to the player whose turn it is.
     * @return Move<int>* Pointer to the selected move.
     */
    Move<int>* get_move(Player<int>* player) override;

    /**
     * @brief Creates a new player.
     *
     * Assigns odd numbers to Player 1 and even numbers to Player 2 based on the symbol provided.
     *
     * @param name Player's name.
     * @param symbol Used here to determine if player is odd (1) or even (2).
     * @param type PlayerType (HUMAN or COMPUTER).
     * @return Player<int>* Pointer to the new player.
     */
    Player<int>* create_player(std::string& name, int symbol, PlayerType type) override;
};

// =================== Game Launcher ===================

/**
 * @brief Entry point to start the Numerical Tic-Tac-Toe game.
 *
 * Sets up the board, UI, and players with their respective number sets,
 * and launches the game loop.
 */
void playNumericalTTT();