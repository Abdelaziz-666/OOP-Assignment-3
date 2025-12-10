/**
 * @class Diamond_Board
 * @brief Represents the 5x5 board for Diamond Tic-Tac-Toe.
 *
 * Inherits from Board<char>. Implements special win condition:
 * 3 marks in one direction AND 4 marks in a different direction.
 */
#ifndef DIAMOND_TICTACTOE_H
#define DIAMOND_TICTACTOE_H

#include "BoardGame_Classes.h"
#include <vector>
#include <algorithm>
#include <limits>
#include <iostream>
#include <set>

#define RESET   "\033[0m"


#define YELLOW  "\033[33m"  // For Warnings / Info


using namespace std;


class Diamond_Board : public Board<char> {
public:
    /** @brief Constructs an empty 5x5 Diamond Tic-Tac-Toe board */
    Diamond_Board();

    /** @brief Applies a player's move to the board
     * @param move Pointer to Move object
     * @return true if move is valid and applied
     */
    bool update_board(Move<char>* move) override;

    /** @brief Checks if the given player has won
     * @param player Pointer to player
     * @return true if player satisfies win condition
     */
    bool is_win(Player<char>* player) override;

    /** @brief Checks if the given player has lost (not applicable here) */
    bool is_lose(Player<char>* player) override;

    /** @brief Checks if the game is a draw
     * @param player Pointer to player
     * @return true if board is full and no win
     */
    bool is_draw(Player<char>* player) override;

    /** @brief Checks if the game is over (win or draw)
     * @param player Pointer to player
     * @return true if game ended
     */
    bool game_is_over(Player<char>* player) override;

    /** @brief Computes status of board lines for AI evaluation
     * @param symbol Player symbol
     * @param has_3 Boolean array for lines with 3 consecutive
     * @param has_4 Boolean array for lines with 4 consecutive
     */
    void get_line_stats(char symbol, bool has_3[], bool has_4[]);

    /** @brief Identifies the exact coordinates of the winning lines
     * @param symbol Player symbol to check for
     * @return Vector of pairs representing coordinates of winning cells
     */
    vector<pair<int, int>> get_winning_coords(char symbol);

    /** @brief Explicit helper to modify board state for AI simulation
     * @param x Row index
     * @param y Column index
     * @param symbol Symbol to place (X, O, or 0)
     */
    void set_cell(int x, int y, char symbol) {
        if (x >= 0 && x < rows && y >= 0 && y < columns) {
            board[x][y] = symbol;
        }
    }

    /** @brief Decrements internal move count for AI backtracking */
    void decrement_moves() { n_moves--; }

    /** @brief Increments internal move count for AI backtracking */
    void increment_moves() { n_moves++; }

private:
    /** @brief Counts maximum consecutive symbols in a line
     * @param line Vector representing a row, column, or diagonal
     * @param symbol Symbol to check
     * @return Maximum consecutive count
     */
    int count_consecutive(const vector<char>& line, char symbol);
};

/**
 * @class Diamond_Player
 * @brief Smart AI Player using Minimax with Alpha-Beta Pruning.
 */
class Diamond_Player : public Player<char> {
public:
    /** @brief Constructor
     * @param name Player name
     * @param symbol Player symbol (X or O)
     * @param type Player type (default COMPUTER)
     */
    Diamond_Player(string name, char symbol, PlayerType type = PlayerType::COMPUTER);

    /** @brief Returns the best move for the current board state
     * @param board Pointer to current board
     * @return Move pointer representing optimal move
     */
    Move<char>* get_optimal_move(Board<char>* board);

private:
    /** @brief Minimax algorithm with alpha-beta pruning
     * @param board Pointer to board
     * @param depth Search depth
     * @param is_max True if maximizing player
     * @param alpha Alpha value
     * @param beta Beta value
     * @param ai_symbol AI symbol
     * @param human_symbol Opponent symbol
     * @return Score of board
     */
    int minimax(Diamond_Board* board, int depth, bool is_max, int alpha, int beta, char ai_symbol, char human_symbol);

    /** @brief Heuristic evaluation of board for AI
     * @param board Pointer to board
     * @param ai_symbol AI symbol
     * @param human_symbol Opponent symbol
     * @return Score value
     */
    int evaluate_board(Diamond_Board* board, char ai_symbol, char human_symbol);
};

/**
 * @class Diamond_UI
 * @brief UI for Diamond Tic-Tac-Toe.
 *
 * Handles input/output for Human and Computer players.
 */
class Diamond_UI : public UI<char> {
public:
    /** @brief Constructor with welcome message */
    Diamond_UI() : UI<char>(string(YELLOW) + "Welcome to Diamond Tic-Tac-Toe" + RESET, 9) {}

    /** @brief Gets move from player (human or AI)
     * @param player Pointer to player
     * @return Move pointer
     */
    Move<char>* get_move(Player<char>* player) override;

    /** @brief Creates player object, using Diamond_Player for AI
     * @param name Player name
     * @param symbol Player symbol
     * @param type Player type
     * @return Pointer to Player object
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /** @brief Displays the 5x5 board rotated to look like a Diamond
     * @param matrix The board matrix
     */
    void display_board_matrix(const vector<vector<char>>& matrix) const override;

    /** @brief Displays the board with winning cells highlighted in color
     * @param matrix The board matrix
     * @param winning_cells Vector of winning coordinates
     */
    void display_winning_board(const vector<vector<char>>& matrix, vector<pair<int, int>>& winning_cells);
};

/**
 * @brief Launches the Diamond Tic-Tac-Toe game with custom loop.
 */
void playDiamondTTT();

#endif // DIAMOND_TICTACTOE_H