/**
 * @file InfinityTTT.h
 * @brief Header file for the Infinity Tic-Tac-Toe game.
 * @details Contains the Board and UI classes specialized for the Infinity variant,
 * where players have a limit of 3 pieces, and the oldest piece disappears on the 4th move.
 */

#ifndef INFINITY_TTT_H
#define INFINITY_TTT_H

#include "BoardGame_Classes.h"
#include <vector>
#include <deque> // Essential for the FIFO (First-In-First-Out) logic
#include <iostream>

using namespace std;

// Color Definitions for UI
#define RESET   "\033[0m"
#define RED     "\033[31m"      // X Color
#define BLUE    "\033[34m"      // O Color
#define GRAY    "\033[90m"      // Fading piece color
#define GREEN_BG "\033[42m"     // Winning background
#define YELLOW  "\033[33m"      // Warnings
#define BOLD    "\033[1m"
#define CYAN "\033[36m"

/**
 * @class InfinityTTT_Board
 * @brief Represents the logic of the Infinity Tic-Tac-Toe board.
 * @details Inherits from the generic Board<char> class. It manages the 3x3 grid
 * and enforces the rule where only the last 3 moves for each player are kept on the board.
 */
class InfinityTTT_Board : public Board<char> {
private:
    /**
     * @brief Queue to track Player X's moves (Row, Col).
     * @details Used to identify the oldest move to remove.
     */
    deque<pair<int, int>> x_moves;

    /**
     * @brief Queue to track Player O's moves (Row, Col).
     * @details Used to identify the oldest move to remove.
     */
    deque<pair<int, int>> o_moves;

public:
    /**
     * @brief Stores the coordinates of the winning line for highlighting.
     * @note Public to allow UI access for coloring.
     */
    vector<pair<int, int>> winning_cells;

    /**
     * @brief Constructor that initializes a 3x3 empty board.
     */
    InfinityTTT_Board();

    /**
     * @brief Destructor.
     */
    ~InfinityTTT_Board() override;

    /**
     * @brief Updates the board with a new move.
     * @details Implements the FIFO logic: if a player has 3 pieces, the oldest is removed before adding the new one.
     * @param move Pointer to the move object containing coordinates and symbol.
     * @return true if the move is valid and executed, false otherwise.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the specified player has won.
     * @param player Pointer to the player to check.
     * @return true if there is a 3-in-a-row, false otherwise.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if the player has lost.
     * @note Not applicable in this game variant usually (returns false).
     * @return Always false.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks for a draw condition.
     * @note Infinity TTT rarely ends in a draw due to piece removal logic.
     * @return Always false.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over (win condition only).
     * @param player Pointer to the player.
     * @return true if someone won.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Identifies which piece will disappear next for a given symbol.
     * @param symbol The player's symbol ('X' or 'O').
     * @return A pair {row, col} of the piece to be removed, or {-1, -1} if fewer than 3 pieces exist.
     */
    pair<int, int> get_next_to_disappear(char symbol);
};

/**
 * @class InfinityTTT_UI
 * @brief Handles the Input/Output for the Infinity Tic-Tac-Toe game.
 * @details Inherits from UI<char>. Responsible for displaying the colored board
 * and getting moves from Human or AI players.
 */
class InfinityTTT_UI : public UI<char> {
public:
    /**
     * @brief Constructor for the UI.
     */
    InfinityTTT_UI();

    /**
     * @brief Factory method to create a player.
     * @param name Name of the player.
     * @param symbol Symbol of the player (X/O).
     * @param type Type of player (Human/Computer).
     * @return Pointer to the newly created Player object.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Gets a move from the player.
     * @details If Human, reads from console. If AI, calculates the best move using Minimax.
     * @param player Pointer to the current player.
     * @return Pointer to the Move object chosen by the player.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Displays the board with colors and visual cues for disappearing pieces.
     * @param board Reference to the InfinityTTT Board.
     * @param currentSymbol The symbol of the player whose turn it is (to show their fading piece).
     */
    void display_colored_board(InfinityTTT_Board& board, char currentSymbol);

private:
    /**
     * @brief Minimax algorithm to determine the best move for AI.
     * @param board The current board state.
     * @param depth Search depth.
     * @param isMaximizing True if it's the AI's turn to maximize score.
     * @param cpuSymbol The AI's symbol.
     * @param humanSymbol The opponent's symbol.
     * @return The score of the board state.
     */
    int minimax(InfinityTTT_Board& board, int depth, bool isMaximizing, char cpuSymbol, char humanSymbol);

    /**
     * @brief Heuristic evaluation of the board (Placeholder).
     * @param board The board to evaluate.
     * @param symbol The symbol to evaluate for.
     * @return Score integer.
     */
    int evaluate_board(InfinityTTT_Board& board, char symbol);
};

/**
 * @brief Main function to run the Infinity Tic-Tac-Toe game loop.
 */
void playInfinityTTT();

#endif