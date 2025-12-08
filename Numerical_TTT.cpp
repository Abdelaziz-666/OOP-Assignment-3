/**
 * @file Numerical_TTT.cpp
 * @brief Implementation of the Numerical Tic-Tac-Toe game.
 *
 * This file contains the logic for a variation of Tic-Tac-Toe where players
 * use numbers instead of X and O. Player 1 uses odd numbers (1, 3, 5, 7, 9)
 * and Player 2 uses even numbers (2, 4, 6, 8). The goal is to get a sum of 15.
 */

 /**
  * @mainpage Numerical Tic-Tac-Toe Documentation
  *
  * @section intro_sec Introduction
  * Numerical Tic-Tac-Toe is a mathematical variant of the classic game played on a 3x3 grid.
  *
  * @section rules_sec Rules
  * - **Grid**: 3x3.
  * - **Player 1**: Uses odd numbers {1, 3, 5, 7, 9}.
  * - **Player 2**: Uses even numbers {2, 4, 6, 8}.
  * - **Objective**: The first player to complete a line (horizontal, vertical, or diagonal)
  * where the numbers add up to **exactly 15** wins.
  * - **Draw**: If all 9 cells are filled and no line sums to 15, the game is a draw.
  */

#include "Numerical_TTT.h"
#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

// =================== Main Driver ===================

/**
 * @brief Main function to setup and run the Numerical Tic-Tac-Toe game.
 *
 * This function initializes the board, the UI, and the players.
 * It assigns specific number sets to Player 1 (Odds) and Player 2 (Evens)
 * and manages the game loop via the GameManager.
 */
void playNumericalTTT() {
    NumTicTacToeBoard board; // our board object
    NumTicTacToeUI ui;       // UI object

    Player<int>* players[2];

    // setup Player 1
    string name;
    int type_choice;
    cout << "Enter name for Player 1: ";
    cin >> name;
    cout << "Is Player 1 \n1. Human \n2. Computer ";
    cin >> type_choice;
    PlayerType p1_type = (type_choice == 2 ? PlayerType::AI : PlayerType::HUMAN);
    // Player 1 gets odd numbers
    players[0] = new NumPlayer(name, { 1,3,5,7,9 }, &board);

    // setup Player 2
    cout << "Enter name for Player 2: ";
    cin >> name;
    cout << "Is Player 2 \n1. Human \n2. Computer ";
    cin >> type_choice;
    PlayerType p2_type = (type_choice == 2 ? PlayerType::AI : PlayerType::HUMAN);
    // Player 2 gets even numbers
    players[1] = new NumPlayer(name, { 2,4,6,8 }, &board);

    // run the game using GameManager
    GameManager<int> game(&board, players, &ui);
    game.run();

    // clean memory
    delete players[0];
    delete players[1];
}

// =================== NumTicTacToeBoard ===================

/**
 * @brief Constructs the 3x3 Numerical Board.
 *
 * Initializes the grid with 0s (representing empty cells) and clears
 * the list of used numbers.
 */
NumTicTacToeBoard::NumTicTacToeBoard() : Board<int>(3, 3) {
    // fill board with 0 (empty)
    for (auto& row : board)
        for (auto& cell : row)
            cell = 0;
    used_numbers.clear(); // clear numbers used
}

/**
 * @brief Updates the board with a move.
 *
 * Validates the move based on:
 * 1. Bounds check (3x3 grid).
 * 2. Cell availability (must be 0).
 * 3. Number availability (must not be in `used_numbers`).
 *
 * @param move Pointer to the Move object containing coordinates and the number.
 * @return true If the move is valid and executed.
 * @return false Otherwise.
 */
bool NumTicTacToeBoard::update_board(Move<int>* move) {
    int x = move->get_x();
    int y = move->get_y();
    int num = move->get_symbol();

    if (x < 0 || x >= rows || y < 0 || y >= columns) return false; // out of bounds
    if (board[x][y] != 0) return false; // already filled
    if (find(used_numbers.begin(), used_numbers.end(), num) != used_numbers.end()) return false; // number already used

    board[x][y] = num;
    used_numbers.push_back(num);
    n_moves++;
    return true;
}

/**
 * @brief Checks if a player has won.
 *
 * The winning condition is strictly defined as any row, column, or diagonal
 * summing up to exactly **15**.
 *
 * @param player Pointer to the player (unused in logic, required by interface).
 * @return true If a line sums to 15.
 */
bool NumTicTacToeBoard::is_win(Player<int>* player) {
    // Lambda to check if 3 cells sum to 15 (and are not empty)
    auto check_line = [&](int a, int b, int c) {
        int v1 = board[a / 3][a % 3], v2 = board[b / 3][b % 3], v3 = board[c / 3][c % 3];
        if (v1 != 0 && v2 != 0 && v3 != 0) return v1 + v2 + v3 == 15;
        return false;
        };

    // Indices for all 8 possible winning lines (0-8 mapping)
    int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8}, // rows
        {0,3,6},{1,4,7},{2,5,8}, // columns
        {0,4,8},{2,4,6}           // diagonals
    };

    for (auto& line : lines)
        if (check_line(line[0], line[1], line[2])) return true;
    return false;
}

/**
 * @brief Checks if the player loses.
 * @return Always false (Game ends on win or draw).
 */
bool NumTicTacToeBoard::is_lose(Player<int>* player) { return false; }

/**
 * @brief Checks for a draw.
 * @return true If 9 moves have been made and no one won.
 */
bool NumTicTacToeBoard::is_draw(Player<int>* player) { return n_moves >= 9 && !is_win(player); }

/**
 * @brief Checks if the game is over.
 * @return true If Win or Draw.
 */
bool NumTicTacToeBoard::game_is_over(Player<int>* player) { return is_win(player) || is_draw(player); }

// =================== NumPlayer ===================

/**
 * @brief Constructs a Numerical Player.
 *
 * @param n Player name.
 * @param nums Vector of allowed numbers (e.g., odds or evens).
 * @param b Pointer to the board.
 */
NumPlayer::NumPlayer(string n, const vector<int>& nums, Board<int>* b)
    : Player<int>(n, 0, PlayerType::HUMAN), allowed_numbers(nums)
{
    set_board_ptr(b); // link to board
}

/**
 * @brief Accessor for the player's available numbers.
 * @return Reference to the vector of allowed numbers.
 */
vector<int>& NumPlayer::get_allowed_numbers() { return allowed_numbers; }

// =================== NumTicTacToeUI ===================

/**
 * @brief Constructs the UI.
 * Displays the specific objective (Sum of 15).
 */
NumTicTacToeUI::NumTicTacToeUI() : UI<int>("Welcome to Numerical Tic-Tac-Toe. Get 15 and you win!", 3) {}

/**
 * @brief Gets a move from the player.
 *
 * - **Human**: Displays available numbers, prompts for input, and removes the chosen number from the list.
 * - **AI**: Simple heuristic; plays the first available number in the first empty cell.
 *
 * @param player Pointer to the current player.
 * @return Move<int>* Pointer to the selected move.
 */
Move<int>* NumTicTacToeUI::get_move(Player<int>* player) {
    int x, y, num;
    NumPlayer* np = dynamic_cast<NumPlayer*>(player); // polymorphism: treat Player<int> as NumPlayer
    if (!np) return nullptr;

    // Determine strategy based on numbers held (Logic specific to implementation)
    // If holding even numbers (start with 2), behaves as simple AI in this context
    bool isAI = (np->get_allowed_numbers()[0] % 2 == 0);

    if (!isAI) { // Human Logic
        while (true) {
            cout << player->get_name() << "'s turn. Allowed numbers: ";
            for (int n : np->get_allowed_numbers()) cout << n << " ";
            cout << "\nEnter row,col,number: ";
            cin >> x >> y >> num;

            // Validate that the player owns this number
            auto it = find(np->get_allowed_numbers().begin(), np->get_allowed_numbers().end(), num);
            if (it != np->get_allowed_numbers().end()) {
                np->get_allowed_numbers().erase(it); // Remove used number
                break;
            }
            cout << "Invalid number, try again.\n";
        }
    }
    else { // Basic AI Logic
        // Pick the first available number
        num = np->get_allowed_numbers()[0];
        np->get_allowed_numbers().erase(np->get_allowed_numbers().begin());

        // Find first empty spot
        auto b = np->get_board_ptr()->get_board_matrix();
        bool placed = false;
        for (int i = 0; i < 3 && !placed; i++)
            for (int j = 0; j < 3 && !placed; j++)
                if (b[i][j] == 0) { x = i; y = j; placed = true; }

        cout << player->get_name() << " (AI) plays " << num << " at " << x << "," << y << "\n";
    }

    return new Move<int>(x, y, num);
}

/**
 * @brief Creates a player object.
 *
 * @param name Player name.
 * @param symbol Indicator for number set (Odd if odd symbol, Even if even).
 * @param type PlayerType.
 * @return Player<int>* Pointer to the new player.
 */
Player<int>* NumTicTacToeUI::create_player(string& name, int symbol, PlayerType type) {
    vector<int> nums;
    if (symbol % 2 == 1) nums = { 1,3,5,7,9 };
    else nums = { 2,4,6,8 };
    return new NumPlayer(name, nums, nullptr);
}