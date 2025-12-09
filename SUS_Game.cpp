/**
 * @file SUS_Game.cpp
 * @brief Implementation of logic and Hybrid AI for SUS Game.
 */
#include "SUS_Game.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <limits>

using namespace std;

// ==========================================
// Utility Functions
// ==========================================


/**
 * @brief Converts a character to uppercase manually.
 *
 * @param c Input character.
 * @return Uppercase character if input is lowercase, else returns input.
 */
char to_upper_manual(char c) {
    if (c >= 'a' && c <= 'z') return c - 32;
    return c;
}
/**
 * @brief Returns the maximum of two integers.
 */
int my_max(int a, int b) { return (a > b) ? a : b; }

/**
 * @brief Returns the minimum of two integers.
 */
int my_min(int a, int b) { return (a < b) ? a : b; }

// ==========================================
// Implementation of SUS_Board
// ==========================================

/**
 * @brief Constructor: Initializes a 3x3 board and sets initial scores to 0.
 */
SUS_Board::SUS_Board() : Board<char>(3, 3) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            board[i][j] = ' ';
        }
    }
}
/**
 * @brief Destructor.
 */
SUS_Board::~SUS_Board() {}

/**
 * @brief Counts the number of new "S-U-S" sequences created by placing a symbol at (r, c).
 *
 * @param r Row index.
 * @param c Column index.
 * @param symbol Symbol placed ('S' or 'U').
 * @return Number of new sequences created.
 */

int SUS_Board::count_new_sus(int r, int c, char symbol) {
    int points = 0;
    int dr[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
    int dc[] = { -1, 0, 1, -1, 1, -1, 0, 1 };

    symbol = to_upper_manual(symbol);

    if (symbol == 'U') {
        if (c > 0 && c < 2 && board[r][c - 1] == 'S' && board[r][c + 1] == 'S') points++;
        if (r > 0 && r < 2 && board[r - 1][c] == 'S' && board[r + 1][c] == 'S') points++;
        if (r > 0 && r < 2 && c > 0 && c < 2 && board[r - 1][c - 1] == 'S' && board[r + 1][c + 1] == 'S') points++;
        if (r > 0 && r < 2 && c > 0 && c < 2 && board[r - 1][c + 1] == 'S' && board[r + 1][c - 1] == 'S') points++;
    }
    else if (symbol == 'S') {
        for (int i = 0; i < 8; i++) {
            int r1 = r + dr[i];
            int r2 = r + 2 * dr[i];
            int c1 = c + dc[i];
            int c2 = c + 2 * dc[i];

            if (r2 >= 0 && r2 < 3 && c2 >= 0 && c2 < 3) {
                if (board[r1][c1] == 'U' && board[r2][c2] == 'S') {
                    points++;
                }
            }
        }
    }
    return points;
}


/**
 * @brief Places a move on the board and updates the score.
 *
 * @param move Pointer to a Move object containing (row, column, symbol).
 * @return true if move was valid and applied, false otherwise.
 */
bool SUS_Board::update_board(Move<char>* move) {
    int r = move->get_x();
    int c = move->get_y();

    if (r < 0 || r >= rows || c < 0 || c >= columns || board[r][c] != ' ') {
        return false;
    }

    char s = to_upper_manual(move->get_symbol());
    board[r][c] = s;
    int gained_points = count_new_sus(r, c, s);
    int current_player_idx = n_moves % 2;
    scores[current_player_idx] += gained_points;
    n_moves++;
    return true;
}
/**
 * @brief Checks whether the game is over (all cells filled).
 *
 * @param player Unused, kept for compatibility.
 * @return true if game is over, false otherwise.
 */
bool SUS_Board::game_is_over(Player<char>* player) {
    return n_moves == 9;
}


/**
 * @brief Placeholder: Win detection not implemented.
 */
bool SUS_Board::is_win(Player<char>* player) { return false; }

/**
 * @brief Placeholder: Lose detection not implemented.
 */
bool SUS_Board::is_lose(Player<char>* player) { return false; }

/**
 * @brief Checks if the game ended in a draw.
 */
bool SUS_Board::is_draw(Player<char>* player) { return game_is_over(player) && scores[0] == scores[1]; }


// ==========================================
// Implementation of SUS_UI
// ==========================================

/**
 * @brief Constructor for UI.
 */
SUS_UI::SUS_UI() : UI<char>("", 3) {}
/**
 * @brief Creates a player object.
 *
 * @param name Player name.
 * @param symbol Player symbol.
 * @param type HUMAN or COMPUTER.
 * @return Pointer to a new Player.
 */
Player<char>* SUS_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}
/**
 * @brief Displays the board with colored symbols and scores.
 *
 * @param b Reference to the board to display.
 */
void SUS_UI::display_colored_board(SUS_Board& b) {
    vector<vector<char>> matrix = b.get_board_matrix();

    cout << "\n-----------------------------";
    cout << "\nScore: Player 1 (S): " << RED << b.get_score(0) << RESET
        << " | Player 2 (U): " << BLUE << b.get_score(1) << RESET;
    cout << "\n-----------------------------\n";

    cout << "     0   1   2\n";
    cout << "   -------------\n";

    for (int i = 0; i < 3; ++i) {
        cout << " " << i << " |";
        for (int j = 0; j < 3; ++j) {
            char cell = matrix[i][j];
            if (cell == 'S') {
                cout << " " << RED << BOLD << "S" << RESET << " |";
            }
            else if (cell == 'U') {
                cout << " " << BLUE << BOLD << "U" << RESET << " |";
            }
            else {
                cout << "   |";
            }
        }
        cout << "\n   -------------\n";
    }
    cout << endl;
}
/**
 * @brief Gets the next move from a player (HUMAN or AI).
 *
 * @param player Pointer to the player making the move.
 * @return Pointer to a new Move object.
 */

Move<char>* SUS_UI::get_move(Player<char>* player) {
    SUS_Board* board = (SUS_Board*)player->get_board_ptr();
    char playerSym = player->get_symbol();

    if (player->get_type() == PlayerType::HUMAN) {
        int r, c;
        while (true) {
            cout << "Player " << BOLD << player->get_name() << RESET << " ("
                << (playerSym == 'S' ? RED : BLUE) << playerSym << RESET << ")"
                << ", enter row and col (e.g., 1 1): ";
            cin >> r >> c;

            if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); continue; }

            if (r >= 0 && r < 3 && c >= 0 && c < 3 && board->get_board_matrix()[r][c] == ' ') {
                return new Move<char>(r, c, playerSym);
            }
            cout << RED << "Invalid move! Try again." << RESET << "\n";
        }
    }
    else {
        cout << YELLOW << player->get_name() << " is thinking..." << RESET << "\n";

        char opponentSym = (playerSym == 'S') ? 'U' : 'S';
        bool am_i_p1 = (board->get_n_moves() % 2 == 0);

        // 1. Greedy Check
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board->get_board_matrix()[i][j] == ' ') {
                    SUS_Board temp = *board;
                    Move<char> m(i, j, playerSym);
                    temp.update_board(&m);
                    int my_idx = am_i_p1 ? 0 : 1;
                    if (temp.get_score(my_idx) > board->get_score(my_idx)) {
                        return new Move<char>(i, j, playerSym);
                    }
                }
            }
        }

        // 2. Defense Check
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board->get_board_matrix()[i][j] == ' ') {
                    SUS_Board temp = *board;
                    Move<char> m(i, j, opponentSym);
                    temp.update_board(&m);
                    int opp_idx = am_i_p1 ? 1 : 0;
                    if (temp.get_score(opp_idx) > board->get_score(opp_idx)) {
                        return new Move<char>(i, j, playerSym);
                    }
                }
            }
        }

        // 3. Minimax Check
        int bestScore = am_i_p1 ? -1000000 : 1000000;
        Move<char>* bestMove = nullptr;
        int firstR = -1, firstC = -1;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board->get_board_matrix()[i][j] == ' ') {
                    if (firstR == -1) { firstR = i; firstC = j; }
                    SUS_Board sim = *board;
                    Move<char> m(i, j, playerSym);
                    sim.update_board(&m);
                    int score = minimax(sim, 9, !am_i_p1, opponentSym, playerSym);
                    if (am_i_p1) {
                        if (score > bestScore) {
                            bestScore = score;
                            if (bestMove) delete bestMove;
                            bestMove = new Move<char>(i, j, playerSym);
                        }
                    }
                    else {
                        if (score < bestScore) {
                            bestScore = score;
                            if (bestMove) delete bestMove;
                            bestMove = new Move<char>(i, j, playerSym);
                        }
                    }
                }
            }
        }
        if (bestMove) return bestMove;
        return new Move<char>(firstR, firstC, playerSym);
    }
}
/**
 * @brief Minimax algorithm for AI decision making.
 *
 * @param board Current board state.
 * @param depth Remaining depth.
 * @param isMaximizing True if maximizing player.
 * @param currentSym Symbol of current player.
 * @param opponentSym Symbol of opponent.
 * @return Score evaluation of the board.
 */


int SUS_UI::minimax(SUS_Board& board, int depth, bool isMaximizing, char currentSym, char opponentSym) {
    if (depth == 0 || board.game_is_over(nullptr)) {
        return (board.get_score(0) - board.get_score(1));
    }
    int bestVal = isMaximizing ? -1000000 : 1000000;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.get_board_matrix()[i][j] == ' ') {
                SUS_Board bSim = board;
                Move<char> m(i, j, currentSym);
                bSim.update_board(&m);
                int val = minimax(bSim, depth - 1, !isMaximizing, opponentSym, currentSym);
                if (isMaximizing) bestVal = my_max(bestVal, val);
                else bestVal = my_min(bestVal, val);
            }
        }
    }
    return bestVal;
}
/**
 * @brief Evaluates the board score (player 1 score - player 2 score).
 */
int SUS_UI::evaluate_board(SUS_Board& board) { return board.get_score(0) - board.get_score(1); }
/**
 * @brief Plays the SUS Game interactively (Human vs Human, Human vs AI, AI vs AI).
 */
// ==========================================
// Main Game Loop
// ==========================================

void playSUSGame() {
    int choice;
    cout << YELLOW << "=== " << BOLD << "SUS Game" << RESET << YELLOW << " ===\n" << RESET;
    cout << "1. Human vs Human\n";
    cout << "2. Human vs Smart AI\n";
    cout << "3. AI vs AI\n";
    cout << "Enter choice: ";
    cin >> choice;

    Player<char>** players = new Player<char>*[2];
    SUS_Board* board = new SUS_Board();
    SUS_UI* ui = new SUS_UI();

    if (choice == 3) {
        players[0] = new Player<char>("AI 1", 'S', PlayerType::COMPUTER);
        players[1] = new Player<char>("AI 2", 'U', PlayerType::COMPUTER);
    }
    else {
        string name1;
        char p1_sym;
        cout << "Enter Player 1 name: "; cin >> name1;
        while (true) {
            cout << "Choose symbol (" << RED << "S" << RESET << "/" << BLUE << "U" << RESET << "): ";
            cin >> p1_sym;
            p1_sym = to_upper_manual(p1_sym);
            if (p1_sym == 'S' || p1_sym == 'U') break;
        }
        players[0] = new Player<char>(name1, p1_sym, PlayerType::HUMAN);

        char p2_sym = (p1_sym == 'S') ? 'U' : 'S';
        if (choice == 2) players[1] = new Player<char>("Computer", p2_sym, PlayerType::COMPUTER);
        else {
            string name2; cout << "Enter Player 2 name: "; cin >> name2;
            players[1] = new Player<char>(name2, p2_sym, PlayerType::HUMAN);
        }
    }

    players[0]->set_board_ptr(board);
    players[1]->set_board_ptr(board);

    Player<char>* currPlayer = players[0];

    while (!board->game_is_over(currPlayer)) {
        cout << YELLOW << "=== " << BOLD << "SUS Game" << RESET << YELLOW << " ===\n" << RESET;
        ui->display_colored_board(*board);

        Move<char>* move = ui->get_move(currPlayer);
        while (!board->update_board(move)) {
            move = ui->get_move(currPlayer);
        }
        currPlayer = (currPlayer == players[0]) ? players[1] : players[0];
    }

    1    ui->display_colored_board(*board);

    cout << GREEN_BG << BOLD << "       GAME OVER!       " << RESET << "\n";

    int s1 = board->get_score(0);
    int s2 = board->get_score(1);

    if (s1 > s2) cout << YELLOW << "Winner: " << RED << players[0]->get_name() << RESET << "\n";
    else if (s2 > s1) cout << YELLOW << "Winner: " << BLUE << players[1]->get_name() << RESET << "\n";
    else cout << YELLOW << "It's a Draw!" << RESET << "\n";

    delete board; delete ui; delete players[0]; delete players[1]; delete[] players;

    cout << "\nPress Enter to exit...";
    cin.ignore(); cin.get();
}