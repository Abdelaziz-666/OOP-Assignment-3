/**
 * @brief Game 5: Misere Tic Tac Toe Implementation
 * * This class applies the "A PIE" principles:
 * - Inheritance: Inherits from the generic Board<char> class.
 * - Polymorphism: Overrides standard win/loss checking methods.
 * - Encapsulation: Keeps game-specific logic contained within this class.
 */

#ifndef MISERE_TIC_TAC_TOE_H
#define MISERE_TIC_TAC_TOE_H

#include "BoardGame_Classes.h"
#include <vector>
#include <iostream>
#include <algorithm>
#include <cstdlib> 
#include <ctime>   

using namespace std;


class MisereBoard : public Board<char> {
public:
    // Constructor initializes the 3x3 board
    MisereBoard();

    /**
     * @brief Updates the board if the move is valid.
     * Returns true if successful, false otherwise.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player won.
     * In Misere, you technically never "win" by moving; you only avoid losing.
     * So this will always return false for the current player.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the player lost.
     * In Misere, you LOSE if you get 3 in a row.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks for a draw (full board, no loser).
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over (either someone lost or it's a draw).
     */
    bool game_is_over(Player<char>* player) override;
};

/**
 * @brief UI implementation for Misere Tic Tac Toe
 * * Handles user input and random computer moves.
 */
class MisereUI : public UI<char> {
public:
    MisereUI(int cellWidth = 3);

    // Factory method to create specific players
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    // logic to get a move from a human or generate a random one for the computer
    Move<char>* get_move(Player<char>* player) override;
};


/**
 * @brief Standalone function to run the Misere Game.
 * Declaring it here allows Menu.cpp to see it and call it.
 */
void run_misere_game();

#endif // MISERE_TIC_TAC_TOE_H