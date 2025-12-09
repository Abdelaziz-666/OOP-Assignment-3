// Ultimate_TTT.cpp
#include "Ultimate_TTT.h"
/**
 * @class Ultimate_Board
 * @brief Represents a 9x9 Ultimate Tic-Tac-Toe board consisting of 9 mini 3x3 boards.
 */
Ultimate_Board::Ultimate_Board() : Board<char>(9, 9) {
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            board[i][j] = ' ';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            mini_board_status[i][j] = ' ';
    next_active_row = -1;
    next_active_col = -1;
    srand(time(0));
}
/**
 * @brief Validates a move for bounds, cell occupancy, and mini-board constraints.
 * @param x Row index of the move.
 * @param y Column index of the move.
 * @return int 0 if valid, non-zero codes for various invalid states:
 *             1 = out of bounds, 2 = occupied, 3 = wrong mini-board, 4 = mini-board closed.
 */

int Ultimate_Board::validate_move(int x, int y) {
    if (x < 0 || x >= 9 || y < 0 || y >= 9) return 1;
    if (board[x][y] != ' ') return 2;
    int mini_r = x / 3, mini_c = y / 3;
    if (next_active_row != -1 && (mini_r != next_active_row || mini_c != next_active_col))
        return 3;
    if (mini_board_status[mini_r][mini_c] != ' ') return 4;
    return 0;
}
/**
 * @brief Updates the board with a player's move and adjusts the active mini-board.
 * @param move Pointer to the Move object.
 * @return true if the move was applied successfully, false otherwise.
 */

bool Ultimate_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();

    if (validate_move(x, y) != 0) return false;

    board[x][y] = move->get_symbol();
    n_moves++;

    int mini_r = x / 3;
    int mini_c = y / 3;

    // تحديث حالة الميني-بورد
    if (mini_board_status[mini_r][mini_c] == ' ') {
        char win = check_mini_board_win(mini_r, mini_c);
        if (win != 0) mini_board_status[mini_r][mini_c] = win;
        else {
            bool full = true;
            for (int i = mini_r * 3; i < mini_r * 3 + 3; i++)
                for (int j = mini_c * 3; j < mini_c * 3 + 3; j++)
                    if (board[i][j] == 0) full = false;
            if (full) mini_board_status[mini_r][mini_c] = 'D';
        }
    }

    // حساب الميني-بورد القادمة
    int next_r = x % 3;
    int next_c = y % 3;

    if (mini_board_status[next_r][next_c] != 0) {
        // إذا الميني-بورد كاملة أو مغلقة، حرية اللعب
        next_active_row = -1;
        next_active_col = -1;
    }
    else {
        next_active_row = next_r;
        next_active_col = next_c;
    }
    return true;
}

/**
 * @brief Checks if a specific mini-board has a winning line.
 * @param r Mini-board row (0-2).
 * @param c Mini-board column (0-2).
 * @return char Symbol of the winner ('X' or 'O'), or ' ' if no winner.
 */
char Ultimate_Board::check_mini_board_win(int r, int c) {
    int sr = r * 3, sc = c * 3;
    for (int i = 0; i < 3; i++) {
        char s = board[sr + i][sc];
        if (s != ' ' && s == board[sr + i][sc + 1] && s == board[sr + i][sc + 2]) return s;
        s = board[sr][sc + i];
        if (s != ' ' && s == board[sr + 1][sc + i] && s == board[sr + 2][sc + i]) return s;
    }
    char s = board[sr][sc];
    if (s != ' ' && s == board[sr + 1][sc + 1] && s == board[sr + 2][sc + 2]) return s;
    s = board[sr][sc + 2];
    if (s != ' ' && s == board[sr + 1][sc + 1] && s == board[sr + 2][sc]) return s;
    return ' ';
}
/**
 * @brief Gets the overall winner symbol of the Ultimate Tic-Tac-Toe game.
 * @return char Symbol of the winner ('X' or 'O'), or ' ' if no winner.
 */
char Ultimate_Board::get_winner_symbol() {
    for (int i = 0; i < 3; i++) {
        if (mini_board_status[i][0] != ' ' && mini_board_status[i][0] != 'D' &&
            mini_board_status[i][0] == mini_board_status[i][1] &&
            mini_board_status[i][0] == mini_board_status[i][2]) return mini_board_status[i][0];

        if (mini_board_status[0][i] != ' ' && mini_board_status[0][i] != 'D' &&
            mini_board_status[0][i] == mini_board_status[1][i] &&
            mini_board_status[0][i] == mini_board_status[2][i]) return mini_board_status[0][i];
    }
    if (mini_board_status[0][0] != ' ' && mini_board_status[0][0] != 'D' &&
        mini_board_status[0][0] == mini_board_status[1][1] &&
        mini_board_status[0][0] == mini_board_status[2][2]) return mini_board_status[0][0];
    if (mini_board_status[0][2] != ' ' && mini_board_status[0][2] != 'D' &&
        mini_board_status[0][2] == mini_board_status[1][1] &&
        mini_board_status[0][2] == mini_board_status[2][0]) return mini_board_status[0][2];
    return ' ';
}
/**
 * @brief Checks if the given player has won the game.
 * @param p Pointer to the Player object.
 * @return true if the player has won.
 */
bool Ultimate_Board::is_win(Player<char>* p) { return get_winner_symbol() == p->get_symbol(); }

/**
 * @brief Checks if the given player has lost the game.
 * @param p Pointer to the Player object.
 * @return true if the player has lost.
 */
bool Ultimate_Board::is_lose(Player<char>* p) { return get_winner_symbol() != ' ' && get_winner_symbol() != p->get_symbol(); }
/**
 * @brief Checks if the game ended in a draw.
 * @param p Pointer to the Player object (unused).
 * @return true if the game is a draw.
 */
bool Ultimate_Board::is_draw(Player<char>*) {
    if (get_winner_symbol() != ' ') return false;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (mini_board_status[i][j] == ' ') return false;
    return true;
}

/**
 * @brief Checks if the game is over (win, lose, or draw).
 * @param p Pointer to the Player object.
 * @return true if the game has ended.
 */
bool Ultimate_Board::game_is_over(Player<char>* p) { return is_win(p) || is_lose(p) || is_draw(p); }
/**
 * @class Ultimate_UI
 * @brief Handles input/output and user interface for Ultimate Tic-Tac-Toe.
 */

 /**
  * @brief Displays the 9x9 board matrix in a formatted way.
  * @param matrix Reference to the 2D vector representing the board.
  */
// ===== UI =====
void Ultimate_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    cout << "\n     0  1  2   3  4  5   6  7  8\n";
    cout << "   " << string(33, '-') << "\n";
    for (int i = 0; i < 9; i++) {
        cout << i << " |";
        for (int j = 0; j < 9; j++) {
            char c = matrix[i][j];
            cout << " " << (c == ' ' ? ' ' : c) << " ";
            if ((j + 1) % 3 == 0) cout << "| ";
        }
        cout << "\n";
        if ((i + 1) % 3 == 0) cout << "   " << string(33, '-') << "\n";
    }
}
/**
 * @brief Creates a player for the Ultimate Tic-Tac-Toe game.
 * @param name Player name.
 * @param symbol Symbol used by the player ('X' or 'O').
 * @param type Player type (HUMAN or COMPUTER).
 * @return Pointer to a new Player object.
 */
Player<char>* Ultimate_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}



/**
 * @brief Gets a move from the player (human or computer), enforcing mini-board constraints.
 * @param player Pointer to the Player object.
 * @return Pointer to a new Move object representing the chosen move.
 */
// ========== Ultimate_UI ==========
Move<char>* Ultimate_UI::get_move(Player<char>* player) {
    Ultimate_Board* u_board = dynamic_cast<Ultimate_Board*>(player->get_board_ptr());
    pair<int, int> active = u_board->get_next_active_board();

    if (player->get_type() == PlayerType::COMPUTER) {
        int x, y;
        do {
            if (active.first != -1) {
                x = (active.first * 3) + (rand() % 3);
                y = (active.second * 3) + (rand() % 3);
            }
            else {
                x = rand() % 9;
                y = rand() % 9;
            }
        } while (u_board->validate_move(x, y) != 0);
        cout << "Computer plays (" << x << ", " << y << ")\n";
        return new Move<char>(x, y, player->get_symbol());
    }

    // Human player
    int x, y;
    while (true) {
        if (active.first != -1) {
            cout << "CONSTRAINT: Must play in Mini-Board (" << active.first << ", " << active.second << ")\n";
            cout << "Available cells: ";
            for (int i = active.first * 3; i < active.first * 3 + 3; i++)
                for (int j = active.second * 3; j < active.second * 3 + 3; j++)
                    if (u_board->get_cell(i, j) == 0)
                        cout << "(" << i << "," << j << ") ";
            cout << "\n";
        }
        else {
            cout << "FREE CHOICE: Play in any active Mini-Board.\n";
        }

        cout << player->get_name() << " (" << player->get_symbol() << ") enter row(0-8) and col(0-8): ";
        if (cin >> x >> y) {
            int status = u_board->validate_move(x, y);
            if (status == 0) return new Move<char>(x, y, player->get_symbol());
            else if (status == 1) cout << "Error: Out of bounds (0-8)!\n";
            else if (status == 2) cout << "Error: Cell is already occupied!\n";
            else if (status == 3) cout << "Error: Wrong Mini-Board!\n";
            else if (status == 4) cout << "Error: That Mini-Board is Closed!\n";
        }
        else {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Invalid input format.\n";
        }
    }
}


/**
 * @brief Launches the Ultimate Tic-Tac-Toe game.
 */
void playUltimateTTT() {
    Ultimate_UI* ui = new Ultimate_UI();
    Ultimate_Board* board = new Ultimate_Board();
    Player<char>** players = ui->setup_players();
    GameManager<char> game(board, players, ui);
    game.run();
    delete board; delete ui; delete players[0]; delete players[1]; delete[] players;
}
