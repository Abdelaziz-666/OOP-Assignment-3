/**
 * @file TTT_5x5.h
 * @brief Header for 5x5 Tic-Tac-Toe game, including board, UI, and runner.
 */

 /**
  * @class TTT5x5_Board
  * @brief Represents the 5x5 Tic-Tac-Toe board.
  * @details Each player tries to form 3-in-a-row sequences. After 24 moves, the player with more sequences wins.
  */

#ifndef TTT_5X5_H
#define TTT_5X5_H

#include "BoardGame_Classes.h"
#include <vector>
#include <cstdlib>
#include <ctime>


class TTT5x5_Board : public Board<char> {
public:
    /**
     * @brief Constructor. Initializes 5x5 board with empty spaces.
     */
    TTT5x5_Board();

    /**
     * @brief Updates the board with a player's move.
     * @param move Pointer to Move object containing coordinates and symbol.
     * @return True if move is valid and applied, false otherwise.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the given player has won.
     * @param p Pointer to player.
     * @return True if player has more sequences than opponent after 24 moves.
     */
    bool is_win(Player<char>* p) override;

    /**
     * @brief Checks if the given player has lost.
     * @param p Pointer to player.
     * @return True if player has fewer sequences than opponent after 24 moves.
     */
    bool is_lose(Player<char>* p) override;

    /**
     * @brief Checks if the game is a draw.
     * @param p Pointer to player.
     * @return True if both players have equal sequences after 24 moves.
     */
    bool is_draw(Player<char>* p) override;

    /**
     * @brief Checks if the game is over.
     * @param p Pointer to player (optional).
     * @return True if all moves have been played.
     */
    bool game_is_over(Player<char>* p) override;

    /**
     * @brief Counts the number of 3-in-a-row sequences for the given symbol.
     * @param s Symbol to count sequences for ('X' or 'O').
     * @return Number of sequences of length 3.
     */
    int count_sequences(char s);
};


/**
 * @class TTT5x5_UI
 * @brief Handles user interface and AI moves for 5x5 Tic-Tac-Toe.
 */
class TTT5x5_UI : public UI<char> {
public:
    /**
     * @brief Constructor. Initializes UI and random seed for AI.
     */
    TTT5x5_UI();

    /**
     * @brief Gets move from a human player or smart AI.
     * @param player Pointer to current player.
     * @return Move pointer with chosen coordinates and symbol.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Creates a player object.
     * @param name Player name.
     * @param symbol Player symbol ('X' or 'O').
     * @param type Human or AI.
     * @return Pointer to created Player object.
     */
    Player<char>* create_player(std::string& name, char symbol, PlayerType type) override;
};


/**
 * @brief Main game loop for 5x5 Tic-Tac-Toe.
 */
void playTTT5x5();

#endif