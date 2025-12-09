#ifndef ULTIMATE_TTT_H
#define ULTIMATE_TTT_H

#include "BoardGame_Classes.h"
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

/**
 * @brief Represents the 9x9 Ultimate Tic-Tac-Toe board
 *        with 3x3 mini-boards inside.
 */
class Ultimate_Board : public Board<char> {
public:
    /**
     * @brief Constructs an empty Ultimate Tic-Tac-Toe board
     *        and initializes mini-board statuses and next active board.
     */
    Ultimate_Board();

    /**
     * @brief Updates the board with a player's move.
     * @param move Pointer to the Move object containing row, col, symbol
     * @return true if move was applied successfully, false otherwise
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the specified player has won the game.
     * @param player Pointer to Player
     * @return true if player has won
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the specified player has lost the game.
     * @param player Pointer to Player
     * @return true if player has lost
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks if the game ended in a draw for the player.
     * @param player Pointer to Player
     * @return true if draw
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over.
     * @param player Pointer to Player
     * @return true if game is over
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Validates a move and returns a code describing status.
     * @param x Row index
     * @param y Column index
     * @return 0=Valid, 1=Out of Bounds, 2=Occupied, 3=Wrong Mini-Board, 4=Closed Board
     */
    int validate_move(int x, int y);

    /**
     * @brief Returns the next mini-board (row,col) where the next player must play.
     * @return pair<int,int> of mini-board indices (-1,-1 if free choice)
     */
    pair<int, int> get_next_active_board() const { return { next_active_row, next_active_col }; }

    /**
     * @brief Returns the symbol of the winner ('X' or 'O'), or 0 if no winner yet.
     */
    char get_winner_symbol();

private:
    char mini_board_status[3][3]; ///< Tracks status of each mini-board: 0=active, 'X'/'O'=winner, 'D'=draw
    int next_active_row;          ///< Row of mini-board where next move must occur
    int next_active_col;          ///< Column of mini-board where next move must occur

    /**
     * @brief Checks if a mini-board has a winner
     * @param mini_r Mini-board row index
     * @param mini_c Mini-board column index
     * @return Symbol of winner ('X'/'O') or 0 if none
     */
    char check_mini_board_win(int mini_r, int mini_c);
};

/**
 * @brief User Interface for Ultimate Tic-Tac-Toe.
 */
class Ultimate_UI : public UI<char> {
public:
    /**
     * @brief Constructor: sets up UI with welcome message.
     */
    Ultimate_UI() : UI<char>("Welcome to Ultimate Tic-Tac-Toe", 3) {}

    /**
     * @brief Prompts human or computer player for a move.
     * @param player Pointer to Player
     * @return Pointer to new Move object
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Creates a player with given name, symbol, and type
     * @param name Player's name
     * @param symbol 'X' or 'O'
     * @param type HUMAN or COMPUTER
     * @return Pointer to new Player object
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Displays the 9x9 board matrix with mini-board separators.
     * @param matrix Reference to board matrix
     */
    void display_board_matrix(const vector<vector<char>>& matrix) const override;
};

/**
 * @brief Runs a full Ultimate Tic-Tac-Toe game.
 */
void playUltimateTTT();

#endif
