#ifndef MEMORYTTT_H
#define MEMORYTTT_H

#include "BoardGame_classes.h"
#include <vector>
#include <iostream>

using namespace std;

/**
 * @file MemoryTTT.h
 * @brief Header for Memory Tic-Tac-Toe game, including board and UI classes.
 */

 /**
  * @class MemoryBoard
  * @brief Represents a 3x3 Memory Tic-Tac-Toe board where marks are hidden.
  *
  * In this variant, players place marks which are immediately hidden. Players must
  * remember positions to plan strategy.
  */
class MemoryBoard : public Board<char> {
    /// Hidden version of the board (not visible to players)
    vector<vector<char>> hidden_board;
public:
    /**
     * @brief Constructor: Initializes the visible and hidden boards.
     */
    MemoryBoard();

    /**
     * @brief Updates the board with a player's move.
     * @param move Pointer to the Move object.
     * @return True if move is valid, false otherwise.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player has won (unused in memory variant, usually false).
     * @param player Pointer to the player.
     * @return True if player wins, false otherwise.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the player has lost.
     * @param player Pointer to the player.
     * @return True if player loses, false otherwise.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks for a draw condition.
     * @param player Pointer to the player.
     * @return True if the game is a draw, false otherwise.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over (win, lose, or draw).
     * @param player Pointer to the player.
     * @return True if game is finished.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Getter for hidden board.
     * @return Hidden board as a 2D char vector.
     */
    vector<vector<char>> get_hidden_board() const { return hidden_board; }
};

/**
 * @class MemoryUI
 * @brief Handles input/output for Memory Tic-Tac-Toe.
 */
class MemoryUI : public UI<char> {
public:
    /**
     * @brief Constructor: Sets up UI for Memory Tic-Tac-Toe.
     * @param cell_width Width of each cell for display purposes.
     */
    MemoryUI(int cell_width = 3);

    /**
     * @brief Gets the next move from a player (Human or AI).
     * @param player Pointer to the player.
     * @return Pointer to Move object with chosen coordinates and symbol.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Creates a player object.
     * @param name Player name.
     * @param symbol Player symbol ('X' or 'O').
     * @param type Human or Computer.
     * @return Pointer to the created Player object.
     */
    Player<char>* create_player(std::string& name, char symbol, PlayerType type);

    /**
     * @brief Sets up the two players (asks for names and types).
     * @return Pointer to array of two Player pointers.
     */
    Player<char>** setup_players();
};

/**
 * @brief Runs the Memory Tic-Tac-Toe game.
 */
void playMemoryTTT();

#endif
