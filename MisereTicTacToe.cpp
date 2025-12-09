/**
 * @file MisereTicTacToe.cpp
 * @brief Implementation of Misere Tic-Tac-Toe game logic and UI.
 */

#include "MisereTicTacToe.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// ==========================================
//               MisereBoard
// ==========================================

/**
 * @brief Constructor: Initializes a 3x3 Misere Tic-Tac-Toe board.
 */
MisereBoard::MisereBoard() : Board<char>(3, 3) {
    n_moves = 0; // Initialize move counter
}

/**
 * @brief Updates the board with a player's move.
 * @param move Pointer to Move object.
 * @return True if move is valid, false otherwise.
 */
bool MisereBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();

    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] != 0) return false;

    board[x][y] = move->get_symbol();
    n_moves++;
    return true;
}

/**
 * @brief Misere variant: no direct win condition.
 * @param player Pointer to player.
 * @return Always false.
 */
bool MisereBoard::is_win(Player<char>* player) {
    return false;
}

/**
 * @brief Checks if the player has lost (made 3-in-a-row).
 * @param player Pointer to player.
 * @return True if player has formed 3 consecutive symbols.
 */
bool MisereBoard::is_lose(Player<char>* player) {
    char symbol = player->get_symbol();

    // Check rows
    for (int i = 0; i < rows; i++)
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
            return true;

    // Check columns
    for (int j = 0; j < columns; j++)
        if (board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol)
            return true;

    // Check diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) return true;
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) return true;

    return false;
}

/**
 * @brief Checks for a draw condition.
 * @param player Pointer to player.
 * @return True if board is full and no player lost.
 */
bool MisereBoard::is_draw(Player<char>* player) {
    return (n_moves == 9 && !is_lose(player));
}

/**
 * @brief Checks if the game is over (loss or draw).
 * @param player Pointer to player.
 * @return True if game is finished.
 */
bool MisereBoard::game_is_over(Player<char>* player) {
    return is_lose(player) || is_draw(player);
}

// ==========================================
//                 MisereUI
// ==========================================

/**
 * @brief Constructor: Sets up the UI with Misere welcome message.
 * @param cellWidth Width of the cells for display.
 */
MisereUI::MisereUI(int cellWidth) : UI<char>(
    "Welcome to Misere Tic-Tac-Toe!\n(Inverse Rule: If you get 3-in-a-row, you LOSE)",
    cellWidth
) {
    srand(static_cast<unsigned int>(time(0)));
}

/**
 * @brief Creates a player.
 * @param name Player name.
 * @param symbol Player symbol ('X' or 'O').
 * @param type Human or AI.
 * @return Pointer to created Player object.
 */
Player<char>* MisereUI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

/**
 * @brief Gets the move from Human or AI.
 * @param player Pointer to current player.
 * @return Move pointer with chosen coordinates and symbol.
 */
Move<char>* MisereUI::get_move(Player<char>* player) {
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\n" << player->get_name() << " (" << player->get_symbol() << "), enter your move (row col): ";
        cin >> x >> y;

        while (cin.fail()) {
            cin.clear();
            cin.ignore(256, '\n');
            cout << "Invalid input. Please enter numbers for row and col: ";
            cin >> x >> y;
        }
    }
    else {
        x = rand() % 3;
        y = rand() % 3;
    }

    return new Move<char>(x, y, player->get_symbol());
}

// ==========================================
//                 Runner
// ==========================================

/**
 * @brief Main function to run Misere Tic-Tac-Toe game.
 */
void run_misere_game() {
    MisereBoard* board = new MisereBoard();
    MisereUI* ui = new MisereUI();

    Player<char>** players = ui->setup_players();
    GameManager<char> game(board, players, ui);

    game.run();

    // Cleanup
    delete board;
    delete ui;
    delete players[0];
    delete players[1];
    delete[] players;
}
