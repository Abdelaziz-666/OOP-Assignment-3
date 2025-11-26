#include "SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;
// ==================== SUS Board Implementation ====================
// Constructor: initialize a 3x3 board with empty spaces and zero scores for both 'S' and 'U'.
SUSBoard::SUSBoard() : Board<char>(3, 3) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = ' ';  // empty cell
    scores['S'] = 0;
    scores['U'] = 0;
    n_moves = 0;      // number of moves made so far
}

// Update the board with a move
// Check for valid bounds, empty cell, and correct symbol ('S' or 'U')
// Update the board, increment move count, and update the score if a new "S-U-S" is formed.
bool SUSBoard::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char sym = move->get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != ' ') return false;
    if (sym != 'S' && sym != 'U') return false;

    board[x][y] = sym;
    n_moves++;

    int newPoints = count_SUS_involving_cell(x, y);  // count new "S-U-S" sequences involving this cell
    if (newPoints > 0) scores[sym] += newPoints;

    // Print current scores after each move
    cout << "\n--- Current Score ---\n";
    cout << "Player S: " << get_score_for('S') << "\n";
    cout << "Player U: " << get_score_for('U') << "\n";
    cout << "----------------------\n";

    return true;
}

// Count the number of "S-U-S" sequences that include the cell (x, y)
// Check all 8 possible lines: 3 rows, 3 columns, 2 diagonals
int SUSBoard::count_SUS_involving_cell(int x, int y) const {
    int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},   // rows
        {0,3,6},{1,4,7},{2,5,8},   // columns
        {0,4,8},{2,4,6}            // diagonals
    };

    int count = 0;
    for (auto& L : lines) {
        int r0 = L[0] / 3, c0 = L[0] % 3;
        int r1 = L[1] / 3, c1 = L[1] % 3;
        int r2 = L[2] / 3, c2 = L[2] % 3;

        // only consider lines that include the current cell
        bool includes = (r0 == x && c0 == y) || (r1 == x && c1 == y) || (r2 == x && c2 == y);
        if (!includes) continue;

        // check if the line forms "S-U-S"
        if (board[r0][c0] == 'S' && board[r1][c1] == 'U' && board[r2][c2] == 'S')
            count++;
    }
    return count;
}

// Get the score for a given symbol
int SUSBoard::get_score_for(char symbol) const {
    auto it = scores.find(symbol);
    if (it == scores.end()) return 0;
    return it->second;
}

// Check if the player has won: they have more "S-U-S" sequences than the other player
bool SUSBoard::is_win(Player<char>* player) {
    if (n_moves < rows * columns) return false;  // game not finished yet
    char sym = player->get_symbol();
    char other = (sym == 'S') ? 'U' : 'S';
    return get_score_for(sym) > get_score_for(other);
}

// Check if the player has lost
bool SUSBoard::is_lose(Player<char>* player) {
    if (n_moves < rows * columns) return false;
    char sym = player->get_symbol();
    char other = (sym == 'S') ? 'U' : 'S';
    return get_score_for(sym) < get_score_for(other);
}

// Check if the game ended in a draw for the player
bool SUSBoard::is_draw(Player<char>* player) {
    if (n_moves < rows * columns) return false;
    char sym = player->get_symbol();
    char other = (sym == 'S') ? 'U' : 'S';
    return get_score_for(sym) == get_score_for(other);
}

// Game over condition: win, lose, or draw
bool SUSBoard::game_is_over(Player<char>* player) {
    return is_win(player) || is_lose(player) || is_draw(player);
}

// ==================== SUS Player Implementation ====================
// Constructor for SUSPlayer
// Initialize the player with name, symbol, board pointer, and type (HUMAN/COMPUTER)
SUSPlayer::SUSPlayer(const std::string& n, char symbol, Board<char>* b, PlayerType type)
    : Player<char>(n, symbol, type)
{
    set_board_ptr(b);
}

// ==================== SUS UI Implementation ====================
SUSUI::SUSUI() : UI<char>("Welcome to SUS (S-U-S)!", 1) {}

// Get the next move for a player
// If player is COMPUTER, pick the first empty cell
// If HUMAN, ask for input until a valid move is provided
Move<char>* SUSUI::get_move(Player<char>* player) {
    if (player->get_type() == PlayerType::COMPUTER) {
        Board<char>* bp = player->get_board_ptr();
        for (int i = 0; i < bp->get_rows(); ++i)
            for (int j = 0; j < bp->get_columns(); ++j)
                if (bp->get_board_matrix()[i][j] == ' ')
                    return new Move<char>(i, j, player->get_symbol());
    }

    int x, y;
    char sym = player->get_symbol();
    Board<char>* bp = player->get_board_ptr();

    while (true) {
        cout << player->get_name() << " (" << sym << ") - enter row and column (r c): ";
        if (!(cin >> x >> y)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }
        if (x < 0 || x >= bp->get_rows() || y < 0 || y >= bp->get_columns()) {
            cout << "Out of bounds! Try again.\n";
            continue;
        }
        if (bp->get_board_matrix()[x][y] != ' ') {
            cout << "Cell (" << x << ", " << y << ") is already taken! Choose another cell.\n";
            continue;
        }
        return new Move<char>(x, y, sym);
    }
}

// Create a player object (HUMAN or COMPUTER)
Player<char>* SUSUI::create_player(std::string& name, char symbol, PlayerType type) {
    return new SUSPlayer(name, symbol, nullptr, type);
}

// ==================== Play SUS Game ====================
void playSUSGame() {
    SUSBoard board;
    SUSUI ui;

    string name[2];
    PlayerType type[2];

    // Ask each player if they are HUMAN or COMPUTER and get their name if human
    for (int i = 0; i < 2; ++i) {
        cout << "Do you want Player " << i + 1 << " (" << (i == 0 ? 'S' : 'U')
            << ") to be a \n 1. Human \n 2. Computer ";
        char choice;
        cin >> choice;
        type[i] = (choice == '2') ? PlayerType::COMPUTER : PlayerType::HUMAN;

        if (type[i] == PlayerType::HUMAN) {
            cout << "Enter name for Player " << i + 1 << " (" << (i == 0 ? 'S' : 'U') << "): ";
            cin >> name[i];
        }
        else {
            name[i] = "Computer " + to_string(i + 1);  // default name for computer
        }
    }

    // Create players
    Player<char>* players[2];
    players[0] = new SUSPlayer(name[0], 'S', &board, type[0]);
    players[1] = new SUSPlayer(name[1], 'U', &board, type[1]);

    // Run the game
    GameManager<char> game(&board, players, &ui);
    game.run();

    // Print final scores and clean up memory
    cout << "Final scores:\n";
    for (int i = 0; i < 2; ++i) {
        cout << players[i]->get_name() << " (" << players[i]->get_symbol() << "): "
            << board.get_score_for(players[i]->get_symbol()) << "\n";
        delete players[i];
    }
}
