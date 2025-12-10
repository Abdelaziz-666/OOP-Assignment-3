/**
 * @file SUS_Game.h
 * @brief Header file for the 'SUS' board game.
 * @details A 3x3 game where players place 'S' or 'U' to form the word "SUS".
 * Points are counted for each sequence formed. The player with the highest score wins.
 */

#ifndef SUS_GAME_H
#define SUS_GAME_H

#include "BoardGame_Classes.h"
#include <vector>
#include <iostream>
#include <string>

using namespace std;

// UI Color Definitions
#define RESET   "\033[0m"
#define RED     "\033[31m"      // Player S Color
#define BLUE    "\033[34m"      // Player U Color
#define YELLOW  "\033[33m"      // AI Thinking
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"
#define GREEN_BG "\033[42m"

/**
 * @class SUS_Board
 * @brief Manages the 3x3 grid and score calculation for the SUS game.
 * @details Inherits from Board<char>. Tracks scores and validates moves.
 */
class SUS_Board : public Board<char> {
private:
    /**
     * @brief Array to store scores for both players.
     * index 0: Player 1, index 1: Player 2.
     */
    int scores[2] = { 0, 0 };

    /**
     * @brief Calculates points gained by a specific move.
     * @details Checks all 8 directions to see if the new piece completes the word "SUS".
     * @param r Row index.
     * @param c Column index.
     * @param symbol The character placed ('S' or 'U').
     * @return Number of new "SUS" sequences formed.
     */
    int count_new_sus(int r, int c, char symbol);

public:
    /**
     * @brief Constructor. Initializes an empty 3x3 board.
     */
    SUS_Board();

    /**
     * @brief Destructor.
     */
    ~SUS_Board() override;

    /**
     * @brief Places a piece and updates the score.
     * @param move Pointer to the move object.
     * @return true if the move is valid, false otherwise.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if a player has won (Not used directly logic).
     * @return Always false (Winner is determined by score comparison at end).
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if a player has lost.
     * @return Always false.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks for a draw (Equal scores when full).
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over (Board is full).
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Getter for player scores.
     * @param playerIndex 0 for Player 1, 1 for Player 2.
     * @return The current score.
     */
    int get_score(int playerIndex) const { return scores[playerIndex]; }
};

/**
 * @class SUS_UI
 * @brief Handles Input/Output for the SUS Game.
 * @details Features a Hybrid AI (Greedy + Minimax) and a scoreboard display.
 */
class SUS_UI : public UI<char> {
public:
    SUS_UI();

    /**
     * @brief Factory method to create players.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Gets the move from Human or AI.
     * @details AI uses a hybrid approach: Check Immediate Win -> Check Threat -> Minimax.
     */
    Move<char>* get_move(Player<char>* player) override;

    /**
     * @brief Displays the board along with the current score.
     */
    void display_colored_board(SUS_Board& board);

private:
    /**
     * @brief Minimax algorithm to maximize score difference.
     * @param board Current board state.
     * @param depth Recursion depth.
     * @param isMaximizing True if it's the AI's turn.
     * @param currentSym Symbol of the current player.
     * @param opponentSym Symbol of the opponent.
     * @return The score difference (My Score - Opponent Score).
     */
    int minimax(SUS_Board& board, int depth, bool isMaximizing, char currentSym, char opponentSym);

    /**
     * @brief Helper to evaluate board state.
     */
    int evaluate_board(SUS_Board& board);
};

/**
 * @brief Main function to run the SUS game loop.
 */
void playSUSGame();

#endif