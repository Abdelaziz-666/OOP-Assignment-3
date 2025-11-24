#include "TTT_4X4.h"

// =================== TTT4_Board ===================
TTT4_Board::TTT4_Board() : Board<char>(4, 4) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
    init_start_positions();
}

void TTT4_Board::init_start_positions() {
    // Example starting positions
    board[0][0] = 'O'; board[0][1] = 'X';
    board[0][2] = 'O'; board[0][3] = 'X';

    board[3][0] = 'X'; board[3][1] = 'O';
    board[3][2] = 'X'; board[3][3] = 'O';
}

// Move token internally
bool TTT4_Board::move_token(int from_x, int from_y, int to_x, int to_y, char symbol) {
    if (from_x < 0 || from_x >= 4 || from_y < 0 || from_y >= 4 ||
        to_x < 0 || to_x >= 4 || to_y < 0 || to_y >= 4) return false;
    if (board[from_x][from_y] != symbol || board[to_x][to_y] != blank_symbol) return false;
    if (!((abs(from_x - to_x) == 1 && from_y == to_y) || (abs(from_y - to_y) == 1 && from_x == to_x)))
        return false;

    board[to_x][to_y] = symbol;
    board[from_x][from_y] = blank_symbol;
    return true;
}

// Adapt existing Move to work with move_token
bool TTT4_Board::update_board(Move<char>* move) {
    // For library compatibility, treat x,y as destination
    // UI should set from_x,from_y as global vars before calling this
    extern int g_from_x, g_from_y;
    return move_token(g_from_x, g_from_y, move->get_x(), move->get_y(), move->get_symbol());
}

// Always satisfy abstract methods
bool TTT4_Board::is_lose(Player<char>* player) { return false; }
bool TTT4_Board::is_draw(Player<char>* player) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (board[i][j] == blank_symbol) return false;
    return true;
}

bool TTT4_Board::is_win(Player<char>* player) {
    char s = player->get_symbol();
    for (int i = 0; i < 4; i++)
        for (int j = 0; j <= 1; j++)
            if ((board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) ||
                (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s))
                return true;

    if ((board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][1] == s && board[1][2] == s && board[2][3] == s) ||
        (board[1][0] == s && board[2][1] == s && board[3][2] == s) ||
        (board[1][1] == s && board[2][2] == s && board[3][3] == s) ||

        (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[0][3] == s && board[1][2] == s && board[2][1] == s) ||
        (board[1][2] == s && board[2][1] == s && board[3][0] == s) ||
        (board[1][3] == s && board[2][2] == s && board[3][1] == s))
        return true;

    return false;
}

bool TTT4_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

// =================== TTT4_UI ===================
TTT4_UI::TTT4_UI() : UI<char>("Welcome to 4x4 Moving Tic-Tac-Toe", 3) {}

// global from coords for compatibility
int g_from_x = -1, g_from_y = -1;

Move<char>* TTT4_UI::get_move(Player<char>* player) {
    int to_x, to_y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << "'s turn. Enter from_x from_y to_x to_y (0-3): ";
        cin >> g_from_x >> g_from_y >> to_x >> to_y;
    }
    else {
        //pick first movable token
        auto b = player->get_board_ptr()->get_board_matrix();
        bool found = false;
        for (int i = 0; i < 4 && !found; i++) {
            for (int j = 0; j < 4 && !found; j++) {
                if (b[i][j] == player->get_symbol()) {
                    int dx[] = { 1,-1,0,0 }, dy[] = { 0,0,1,-1 };
                    for (int k = 0; k < 4; k++) {
                        int nx = i + dx[k], ny = j + dy[k];
                        if (nx >= 0 && nx < 4 && ny >= 0 && ny < 4 && b[nx][ny] == TTT4_Board::blank_symbol) {
                            g_from_x = i; g_from_y = j; to_x = nx; to_y = ny;
                            cout << player->get_name() << " moves from "
                                << g_from_x << "," << g_from_y << " to "
                                << to_x << "," << to_y << endl;
                            found = true; break;
                        }
                    }
                }
            }
        }
    }

    return new Move<char>(to_x, to_y, player->get_symbol()); // only destination
}

Player<char>* TTT4_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

// =================== playTTT4x4 ===================
void playTTT4x4() {
    TTT4_UI* ui = new TTT4_UI();
    TTT4_Board* board = new TTT4_Board();

    Player<char>** players = ui->setup_players();

    GameManager<char> game(board, players, ui);
    game.run();

    delete players[0];
    delete players[1];
    delete[] players;
    delete board;
    delete ui;
}
