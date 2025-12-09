/**
 * @file ObstaclesTTT.h
 * @brief Header file for the Obstacles Tic-Tac-Toe game.
 *
 * This file declares the classes for a 6x6 Tic-Tac-Toe variant where
 * the game environment changes dynamically by adding obstacles (blocked cells)
 * as the game progresses.
 */

#pragma once
#include <iostream>
#include <vector>
#include "BoardGame_Classes.h"

using namespace std;

// =================== ObstaclesTTT_Board ===================

/**
 * @class ObstaclesTTT_Board
 * @brief Represents a 6x6 Tic-Tac-Toe board with dynamic obstacles.
 *
 * This class extends the generic `Board` class. It manages a 6x6 grid
 * where players try to get 4 symbols in a row. A unique feature is the
 * automatic generation of "obstacles" (blocked cells) every specific number of moves.
 */
class ObstaclesTTT_Board : public Board<char> {
public:
    /**
     * @brief Symbol representing an empty, playable cell.
     */
    static const char empty_symbol;

    /**
     * @brief Symbol representing a blocked cell (obstacle).
     */
    static const char obstacle_symbol;

    /**
     * @brief Constructs the Obstacles game board.
     *
     * Initializes a 6x6 grid, sets all cells to empty, and seeds the random
     * number generator for obstacle placement.
     */
    ObstaclesTTT_Board();

    /**
     * @brief Updates the board with a move and potentially adds obstacles.
     *
     * Places the player's symbol on the board. Additionally, checks the
     * total move count; if a threshold is reached (e.g., every 2 moves),
     * it triggers `add_obstacles()` to block random cells.
     *
     * @param move Pointer to the Move object containing coordinates and symbol.
     * @return true If the move was valid and executed.
     * @return false If the move was invalid (out of bounds or cell occupied).
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if a player has won.
     *
     * Scans for **4 consecutive symbols** horizontally, vertically, or diagonally.
     *
     * @param player Pointer to the player to check.
     * @return true If the player has 4 in a row.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if a player has lost.
     * @note Not used in this variant (returns false).
     * @param player Pointer to the player.
     * @return false Always.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the game is a draw.
     *
     * A draw occurs if the board is full (no empty cells left) and no winner exists.
     *
     * @param player Pointer to the player.
     * @return true If the board is full.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Determines if the game is over.
     * @param player Pointer to the player.
     * @return true If there is a winner or a draw.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Adds random obstacles to the board.
     *
     * Selects random empty cells and converts them into obstacles ('#'),
     * preventing players from using them.
     *
     * @param count The number of obstacles to add (default is 2).
     */
    void add_obstacles(int count = 2);

private:
    /**
     * @brief Validates if coordinates are within the 6x6 grid.
     * @param x Row index.
     * @param y Column index.
     * @return true If valid.
     */
    bool in_bounds(int x, int y) const;

    /**
     * @brief Checks if there is at least one empty cell remaining.
     * @return true If an empty cell exists.
     */
    bool has_empty_cell() const;
};

// =================== ObstaclesTTT_UI ===================

/**
 * @class ObstaclesTTT_UI
 * @brief Manages the User Interface for Obstacles Tic-Tac-Toe.
 *
 * Handles player input (coordinates for Human, random strategy for AI)
 * and displays the game state.
 */
class ObstaclesTTT_UI : public UI<char> {
public:
    /**
     * @brief Constructs the UI object.
     * Displays the welcome message.
     */
    ObstaclesTTT_UI();

    /**
     * @brief Obtains a move from the player.
     *
     * - **Human**: Prompts for row and column indices.
     * - **Computer**: Selects a random empty cell.
     *
     * @param player Pointer to the player whose turn it is.
     * @return Move<char>* Pointer to the selected move.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Creates a new player.
     * @param name Player's name.
     * @param symbol Player's symbol.
     * @param type PlayerType (HUMAN or COMPUTER).
     * @return Player<char>* Pointer to the newly created player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
};

// =================== Game Launcher ===================

/**
 * @brief Entry point to start the Obstacles Tic-Tac-Toe game.
 *
 * Initializes the board and UI, sets up players, and runs the game loop.
 */
void playObstaclesTTT();