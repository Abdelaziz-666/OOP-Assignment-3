// Ultimate_TTT.h
#ifndef ULTIMATE_TTT_H
#define ULTIMATE_TTT_H

#include "BoardGame_Classes.h"
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

/**
 * @class Ultimate_Board
 * @brief Represents a 9x9 Ultimate Tic-Tac-Toe board consisting of 9 mini 3x3 boards.
 */
class Ultimate_Board : public Board<char> {
public:
    /**
     * @brief Constructor initializes the 9x9 board and mini-board statuses.
     */
    Ultimate_Board();

    /**
     * @brief Updates the board with a player's move.
     * @param move Pointer to the Move object.
     * @return true if the move was successfully applied.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the given player has won the game.
     * @param player Pointer to the Player object.
     * @return true if the player has won.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the given player has lost the game.
     * @param player Pointer to the Player object.
     * @return true if the player has lost.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the game ended in a draw.
     * @param player Pointer to the Player object.
     * @return true if the game is a draw.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over (win, lose, or draw).
     * @param player Pointer to the Player object.
     * @return true if the game has ended.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Validates a move for bounds, cell occupancy, and mini-board constraints.
     * @param x Row index of the move.
     * @param y Column index of the move.
     * @return int 0 if valid, non-zero codes for various invalid states.
     */
    int validate_move(int x, int y);

    /**
     * @brief Gets the next active mini-board where the player must play.
     * @return pair<int,int> Row and column of the next active mini-board. {-1,-1} if free choice.
     */
    pair<int, int> get_next_active_board() const { return { next_active_row, next_active_col }; }

    /**
     * @brief Gets the overall winner symbol of the Ultimate Tic-Tac-Toe game.
     * @return char Symbol of the winner ('X' or 'O'), or ' ' if no winner.
     */
    char get_winner_symbol();

private:
    char mini_board_status[3][3]; /**< Status of each mini-board: ' ' = active, 'X','O','D' for draw */
    int next_active_row;           /**< Row index of the next active mini-board (-1 if free) */
    int next_active_col;           /**< Column index of the next active mini-board (-1 if free) */

    /**
     * @brief Checks if a specific mini-board has a winning line.
     * @param mini_r Mini-board row (0-2).
     * @param mini_c Mini-board column (0-2).
     * @return char Symbol of the winner ('X' or 'O'), or ' ' if no winner.
     */
    char check_mini_board_win(int mini_r, int mini_c);
};

/**
 * @class Ultimate_UI
 * @brief Handles input/output and user interface for Ultimate Tic-Tac-Toe.
 */
class Ultimate_UI : public UI<char> {
public:
    /**
     * @brief Constructor initializes UI with game title and max players.
     */
    Ultimate_UI() : UI<char>("Welcome to Ultimate Tic-Tac-Toe", 3) {}

    /**
     * @brief Gets a move from the player (human or computer), enforcing mini-board constraints.
     * @param player Pointer to the Player object.
     * @return Pointer to a new Move object representing the chosen move.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Creates a player for the Ultimate Tic-Tac-Toe game.
     * @param name Player name.
     * @param symbol Symbol used by the player ('X' or 'O').
     * @param type Player type (HUMAN or COMPUTER).
     * @return Pointer to a new Player object.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Displays the 9x9 board matrix in a formatted way.
     * @param matrix Reference to the 2D vector representing the board.
     */
    void display_board_matrix(const vector<vector<char>>& matrix) const override;
};

/**
 * @brief Launches the Ultimate Tic-Tac-Toe game.
 */
void playUltimateTTT();

#endif // ULTIMATE_TTT_H
