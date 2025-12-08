#include "TTT_5x5.h"
#include <iostream>
#include <climits>
using namespace std;

// ========================================================
//                         BOARD
// ========================================================

TTT5x5_Board::TTT5x5_Board() : Board<char>(5, 5) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = ' ';
}

bool TTT5x5_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char s = move->get_symbol();

    if (x < 0 || x >= 5 || y < 0 || y >= 5) return false;
    if (board[x][y] != ' ') return false;

    board[x][y] = s;
    n_moves++;
    return true;
}

int TTT5x5_Board::count_sequences(char s) {
    int cnt = 0;

    // Horizontal
    for (int i = 0; i < 5; i++)
        for (int j = 0; j <= 2; j++)
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s)
                cnt++;

    // Vertical
    for (int j = 0; j < 5; j++)
        for (int i = 0; i <= 2; i++)
            if (board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s)
                cnt++;

    // \ diagonal
    for (int i = 0; i <= 2; i++)
        for (int j = 0; j <= 2; j++)
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
                cnt++;

    // / diagonal
    for (int i = 0; i <= 2; i++)
        for (int j = 2; j < 5; j++)
            if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s)
                cnt++;

    return cnt;
}

bool TTT5x5_Board::is_win(Player<char>* p) {
    if (n_moves < 24) return false;

    char s = p->get_symbol();
    char op = (s == 'X' ? 'O' : 'X');

    return count_sequences(s) > count_sequences(op);
}

bool TTT5x5_Board::is_lose(Player<char>* p) {
    if (n_moves < 24) return false;

    char s = p->get_symbol();
    char op = (s == 'X' ? 'O' : 'X');

    return count_sequences(s) < count_sequences(op);
}

bool TTT5x5_Board::is_draw(Player<char>* p) {
    if (n_moves < 24) return false;

    char s = p->get_symbol();
    char op = (s == 'X' ? 'O' : 'X');

    return count_sequences(s) == count_sequences(op);
}

bool TTT5x5_Board::game_is_over(Player<char>* p) {
    return n_moves == 24;
}



// ========================================================
//                 AI Helper Functions
// ========================================================

int evaluate_board(vector<vector<char>>& b, char me) {
    char opp = (me == 'X' ? 'O' : 'X');

    auto score = [&](char s) {
        int cnt = 0;

        // Horizontal
        for (int i = 0; i < 5; i++)
            for (int j = 0; j <= 2; j++)
                if (b[i][j] == s && b[i][j + 1] == s && b[i][j + 2] == s)
                    cnt++;

        // Vertical
        for (int j = 0; j < 5; j++)
            for (int i = 0; i <= 2; i++)
                if (b[i][j] == s && b[i + 1][j] == s && b[i + 2][j] == s)
                    cnt++;

        // \ diagonal
        for (int i = 0; i <= 2; i++)
            for (int j = 0; j <= 2; j++)
                if (b[i][j] == s && b[i + 1][j + 1] == s && b[i + 2][j + 2] == s)
                    cnt++;

        // / diagonal
        for (int i = 0; i <= 2; i++)
            for (int j = 2; j < 5; j++)
                if (b[i][j] == s && b[i + 1][j - 1] == s && b[i + 2][j - 2] == s)
                    cnt++;

        return cnt;
        };

    int mySeq = score(me);
    int opSeq = score(opp);

    return mySeq * 10 - opSeq * 10;
}



int minimax(vector<vector<char>>& b, int depth, bool maximizing, char me) {
    if (depth == 0)
        return evaluate_board(b, me);

    char opp = (me == 'X' ? 'O' : 'X');
    char cur = maximizing ? me : opp;

    int best = maximizing ? INT_MIN : INT_MAX;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (b[i][j] == ' ') {

                b[i][j] = cur;

                int val = minimax(b, depth - 1, !maximizing, me);

                b[i][j] = ' ';

                if (maximizing)
                    best = max(best, val);
                else
                    best = min(best, val);
            }
        }
    }

    return best;
}



// ========================================================
//                          UI
// ========================================================

TTT5x5_UI::TTT5x5_UI() : UI(3) {
    srand(time(NULL));
}

Player<char>* TTT5x5_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

Move<char>* TTT5x5_UI::get_move(Player<char>* p) {
    int x, y;

    // ====================================================
    //                 SMART COMPUTER MOVE
    // ====================================================
    if (p->get_type() == PlayerType::COMPUTER) {

        auto b = p->get_board_ptr()->get_board_matrix();

        int bestScore = INT_MIN;
        int bestX = -1, bestY = -1;

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {

                if (b[i][j] == ' ') {

                    b[i][j] = p->get_symbol();

                    int sc = minimax(b, 4, false, p->get_symbol());

                    b[i][j] = ' ';

                    if (sc > bestScore) {
                        bestScore = sc;
                        bestX = i;
                        bestY = j;
                    }
                }
            }
        }

        cout << p->get_name() << " (Smart AI) chooses: "
            << bestX << " " << bestY << endl;

        return new Move<char>(bestX, bestY, p->get_symbol());
    }

    // ====================================================
    //                      HUMAN
    // ====================================================
    cout << p->get_name() << " (" << p->get_symbol()
        << ") enter row and column: ";
    cin >> x >> y;

    return new Move<char>(x, y, p->get_symbol());
}



// ========================================================
//                        Runner
// ========================================================

void playTTT5x5() {
    TTT5x5_Board* board = new TTT5x5_Board();
    TTT5x5_UI* ui = new TTT5x5_UI();

    Player<char>** players = ui->setup_players();

    GameManager<char> game(board, players, ui);
    game.run();
}
