#include "Ultimate_TTT.h"
#include <cstdlib> 
#include <ctime>   

// =============================================================================
// Ultimate_Board Implementation
// =============================================================================

/**
 * @brief Constructor: Initializes a 9x9 Ultimate Tic-Tac-Toe board.
 *        Also initializes the 3x3 mini-board status and random seed.
 */
Ultimate_Board::Ultimate_Board() : Board<char>(9, 9) {
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            board[i][j] = 0;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            mini_board_status[i][j] = 0;

    next_active_row = -1;
    next_active_col = -1;
    srand(time(0));
}

/**
 * @brief Validates a move on the Ultimate board.
 * @param x Row index (0-8)
 * @param y Column index (0-8)
 * @return Error code: 0=Valid, 1=Bounds, 2=Occupied, 3=Wrong Board, 4=Closed Board
 */
int Ultimate_Board::validate_move(int x, int y) {
    if (x < 0 || x >= 9 || y < 0 || y >= 9) return 1;
    if (board[x][y] != 0) return 2;

    int mini_r = x / 3;
    int mini_c = y / 3;

    if (next_active_row != -1) {
        if (mini_r != next_active_row || mini_c != next_active_col) return 3;
    }

    if (mini_board_status[mini_r][mini_c] != 0) return 4;

    return 0;
}

/**
 * @brief Updates the Ultimate board with the player's move.
 * @param move Pointer to the Move object
 * @return True if move applied successfully
 */
bool Ultimate_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();

    if (validate_move(x, y) != 0) return false;

    board[x][y] = move->get_symbol();
    n_moves++;

    int mini_r = x / 3;
    int mini_c = y / 3;

    if (mini_board_status[mini_r][mini_c] == 0) {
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

    int next_r = x % 3;
    int next_c = y % 3;

    if (mini_board_status[next_r][next_c] != 0) {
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
 * @brief Checks for a winner in a mini-board
 * @param r Mini-board row index (0-2)
 * @param c Mini-board column index (0-2)
 * @return Symbol of winner or 0 if none
 */
char Ultimate_Board::check_mini_board_win(int r, int c) {
    int start_r = r * 3;
    int start_c = c * 3;

    for (int i = 0; i < 3; i++) {
        char s = board[start_r + i][start_c];
        if (s != 0 && s == board[start_r + i][start_c + 1] && s == board[start_r + i][start_c + 2]) return s;

        s = board[start_r][start_c + i];
        if (s != 0 && s == board[start_r + 1][start_c + i] && s == board[start_r + 2][start_c + i]) return s;
    }

    char s = board[start_r][start_c];
    if (s != 0 && s == board[start_r + 1][start_c + 1] && s == board[start_r + 2][start_c + 2]) return s;

    s = board[start_r][start_c + 2];
    if (s != 0 && s == board[start_r + 1][start_c + 1] && s == board[start_r + 2][start_c]) return s;

    return 0;
}

/**
 * @brief Checks for the overall winner in Ultimate Tic-Tac-Toe
 * @return Symbol of winner or 0 if none
 */
char Ultimate_Board::get_winner_symbol() {
    for (int i = 0; i < 3; i++) {
        if (mini_board_status[i][0] != 0 && mini_board_status[i][0] != 'D' &&
            mini_board_status[i][0] == mini_board_status[i][1] &&
            mini_board_status[i][0] == mini_board_status[i][2]) return mini_board_status[i][0];

        if (mini_board_status[0][i] != 0 && mini_board_status[0][i] != 'D' &&
            mini_board_status[0][i] == mini_board_status[1][i] &&
            mini_board_status[0][i] == mini_board_status[2][i]) return mini_board_status[0][i];
    }
    if (mini_board_status[0][0] != 0 && mini_board_status[0][0] != 'D' &&
        mini_board_status[0][0] == mini_board_status[1][1] &&
        mini_board_status[0][0] == mini_board_status[2][2]) return mini_board_status[0][0];

    if (mini_board_status[0][2] != 0 && mini_board_status[0][2] != 'D' &&
        mini_board_status[0][2] == mini_board_status[1][1] &&
        mini_board_status[0][2] == mini_board_status[2][0]) return mini_board_status[0][2];

    return 0;
}

bool Ultimate_Board::is_win(Player<char>* player) { return get_winner_symbol() == player->get_symbol(); }
bool Ultimate_Board::is_lose(Player<char>* player) { return get_winner_symbol() != 0 && get_winner_symbol() != player->get_symbol(); }
bool Ultimate_Board::is_draw(Player<char>* player) {
    if (is_win(player) || is_lose(player)) return false;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (mini_board_status[i][j] == 0) return false;
    return true;
}
bool Ultimate_Board::game_is_over(Player<char>* player) { return is_win(player) || is_lose(player) || is_draw(player); }

// =============================================================================
// Ultimate_UI Implementation
// =============================================================================

/**
 * @brief Displays the 9x9 board with mini-board separators
 */
void Ultimate_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    cout << "\n     0  1  2   3  4  5   6  7  8\n";
    cout << "   " << string(33, '-') << "\n";
    for (int i = 0; i < 9; i++) {
        cout << i << " |";
        for (int j = 0; j < 9; j++) {
            char c = matrix[i][j];
            if (c == 0) cout << " . "; else cout << " " << c << " ";
            if ((j + 1) % 3 == 0) cout << "| ";
        }
        cout << "\n";
        if ((i + 1) % 3 == 0) cout << "   " << string(33, '-') << "\n";
    }
}

Player<char>* Ultimate_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

/**
 * @brief Gets move from human or computer for Ultimate Tic-Tac-Toe
 */
Move<char>* Ultimate_UI::get_move(Player<char>* player) {
    Ultimate_Board* u_board = dynamic_cast<Ultimate_Board*>(player->get_board_ptr());
    pair<int, int> active = u_board->get_next_active_board();

    if (player->get_type() == PlayerType::HUMAN) {
        if (active.first != -1) {
            int r_start = active.first * 3;
            int r_end = r_start + 2;
            int c_start = active.second * 3;
            int c_end = c_start + 2;
            cout << "CONSTRAINT: Must play in Mini-Board (" << active.first << ", " << active.second << ")\n";
            cout << " >> Valid Inputs: Row " << r_start << "-" << r_end << ", Col " << c_start << "-" << c_end << "\n";
        }
        else {
            cout << "FREE CHOICE: Play in any active Mini-Board.\n";
        }
    }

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

    int x, y;
    while (true) {
        cout << player->get_name() << " (" << player->get_symbol() << ") enter row (0-8) and col (0-8): ";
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
            cout << "Invalid format.\n";
        }
    }
}

/**
 * @brief Runs a full Ultimate Tic-Tac-Toe game
 */
void playUltimateTTT() {
    Ultimate_UI* ui = new Ultimate_UI();
    Ultimate_Board* board = new Ultimate_Board();
    Player<char>** players = ui->setup_players();
    GameManager<char> game(board, players, ui);
    game.run();
    delete board; delete ui; delete players[0]; delete players[1]; delete[] players;
}
