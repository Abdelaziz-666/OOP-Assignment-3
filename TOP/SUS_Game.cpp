#include "SUS_Game.h"
#include <iostream>

using namespace std;

// دوال مساعدة يدوية
char to_upper_manual(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 32;
    }
    return c;
}

int my_max(int a, int b) {
    return (a > b) ? a : b;
}

int my_min(int a, int b) {
    return (a < b) ? a : b;
}

// دالة مسح الشاشة
void clear_screen_sus() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[1;1H";
#endif
}

// ==========================================
// Implementation of SUS_Board
// ==========================================

SUS_Board::SUS_Board() : Board<char>(3, 3) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            board[i][j] = ' ';
        }
    }
}

SUS_Board::~SUS_Board() {}

int SUS_Board::count_new_sus(int r, int c, char symbol) {
    int points = 0;
    int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

    symbol = to_upper_manual(symbol);

    if (symbol == 'U') {
        if (c > 0 && c < 2 && board[r][c-1] == 'S' && board[r][c+1] == 'S') points++;
        if (r > 0 && r < 2 && board[r-1][c] == 'S' && board[r+1][c] == 'S') points++;
        if (r > 0 && r < 2 && c > 0 && c < 2 && board[r-1][c-1] == 'S' && board[r+1][c+1] == 'S') points++;
        if (r > 0 && r < 2 && c > 0 && c < 2 && board[r-1][c+1] == 'S' && board[r+1][c-1] == 'S') points++;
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

bool SUS_Board::update_board(Move<char>* move) {
    int r = move->get_x();
    int c = move->get_y();
    char s = to_upper_manual(move->get_symbol());

    if (r < 0 || r >= rows || c < 0 || c >= columns || board[r][c] != ' ') {
        return false;
    }

    board[r][c] = s;
    int gained_points = count_new_sus(r, c, s);

    int current_player_idx = n_moves % 2;
    scores[current_player_idx] += gained_points;

    n_moves++;
    return true;
}

bool SUS_Board::game_is_over(Player<char>* player) {
    return n_moves == 9;
}

bool SUS_Board::is_win(Player<char>* player) { return false; }
bool SUS_Board::is_lose(Player<char>* player) { return false; }
bool SUS_Board::is_draw(Player<char>* player) {
    return game_is_over(player) && scores[0] == scores[1];
}

// ==========================================
// Implementation of SUS_UI
// ==========================================

SUS_UI::SUS_UI() : UI<char>("", 0) {}

Player<char>* SUS_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

void SUS_UI::display_colored_board(SUS_Board& b) {
    vector<vector<char>> matrix = b.get_board_matrix();

    cout << "\n" << YELLOW << "-----------------------------" << RESET;
    cout << "\nScore: " << BOLD << "Player 1: " << RED << b.get_score(0) << RESET
         << " | " << BOLD << "Player 2: " << BLUE << b.get_score(1) << RESET;
    cout << "\n" << YELLOW << "-----------------------------" << RESET << "\n";

    cout << "     0   1   2\n";
    cout << CYAN << "   ╔═══╤═══╤═══╗" << RESET << "\n";

    for (int i = 0; i < 3; ++i) {
        cout << CYAN << " " << i << " " << RESET << CYAN << "║" << RESET;
        for (int j = 0; j < 3; ++j) {
            char cell = matrix[i][j];
            cout << " ";
            if (cell == 'S') cout << RED << BOLD << "S" << RESET;
            else if (cell == 'U') cout << BLUE << BOLD << "U" << RESET;
            else cout << " ";
            cout << " ";
            if (j < 2) cout << CYAN << "│" << RESET;
        }
        cout << CYAN << "║" << RESET << "\n";
        if (i < 2) cout << "   " << CYAN << "╟───┼───┼───╢" << RESET << "\n";
    }
    cout << "   " << CYAN << "╚═══╧═══╧═══╝" << RESET << "\n";
}

Move<char>* SUS_UI::get_move(Player<char>* player) {
    SUS_Board* board = (SUS_Board*)player->get_board_ptr();
    char playerSym = player->get_symbol();

    if (player->get_type() == PlayerType::HUMAN) {
        int r, c;
        while (true) {
            cout << "Player " << BOLD << player->get_name() << RESET
                 << " (" << (playerSym == 'S' ? RED : BLUE) << playerSym << RESET << ")"
                 << ", enter row and col [e.g. 1 1]: ";
            cin >> r >> c;

            if (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); continue; }

            if (r >= 0 && r < 3 && c >= 0 && c < 3 && board->get_board_matrix()[r][c] == ' ') {
                return new Move<char>(r, c, playerSym);
            }
            cout << RED << "Invalid move! Cell busy or out of range." << RESET << "\n";
        }
    } else {
        // AI Logic
        cout << YELLOW << player->get_name() << " is thinking..." << RESET << "\n";

        char opponentSym = (playerSym == 'S') ? 'U' : 'S';
        bool am_i_p1 = (board->get_n_moves() % 2 == 0);

        int bestScore = am_i_p1 ? -1000000 : 1000000;
        Move<char>* bestMove = nullptr;
        int AI_DEPTH = 9;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board->get_board_matrix()[i][j] == ' ') {
                    SUS_Board sim = *board;
                    Move<char> m(i, j, playerSym);
                    sim.update_board(&m);

                    int score = minimax(sim, AI_DEPTH, !am_i_p1, opponentSym, playerSym);

                    if (am_i_p1) { // P1 wants Max
                        if (score > bestScore) {
                            bestScore = score;
                            if (bestMove) delete bestMove;
                            bestMove = new Move<char>(i, j, playerSym);
                        }
                    } else { // P2 wants Min
                        if (score < bestScore) {
                            bestScore = score;
                            if (bestMove) delete bestMove;
                            bestMove = new Move<char>(i, j, playerSym);
                        }
                    }
                }
            }
        }
        return bestMove;
    }
}

// ==========================================
// AI Implementation (Minimax)
// ==========================================

int SUS_UI::evaluate_board(SUS_Board& board) { return 0; }

int SUS_UI::minimax(SUS_Board& board, int depth, bool isMaximizing, char currentSym, char opponentSym) {
    if (depth == 0 || board.game_is_over(nullptr)) {
        int p1 = board.get_score(0);
        int p2 = board.get_score(1);
        return (p1 - p2);
    }

    int bestVal = isMaximizing ? -1000000 : 1000000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.get_board_matrix()[i][j] == ' ') {
                SUS_Board bSim = board;
                Move<char> m(i, j, currentSym);
                bSim.update_board(&m);

                int val = minimax(bSim, depth - 1, !isMaximizing, opponentSym, currentSym);

                if (isMaximizing) {
                    bestVal = my_max(bestVal, val);
                } else {
                    bestVal = my_min(bestVal, val);
                }
            }
        }
    }
    return bestVal;
}

// ==========================================
// Main Game Loop
// ==========================================

void playSUSGame() {
    clear_screen_sus();
    int choice;
    cout << CYAN << "=== " << BOLD << "SUS Game (Game 1)" << RESET << CYAN << " ===\n" << RESET;
    cout << "Rules: Players take turns placing their assigned letter (S or U).\n";
    cout << "Objective: Form 'S-U-S' sequences. Most points wins.\n\n";
    cout << "1. Human vs Human\n";
    cout << "2. Human vs Smart AI\n";
    cout << "3. Smart AI vs Smart AI\n"; // الخيار الجديد
    cout << "Enter choice: ";
    cin >> choice;

    Player<char>* players[2];
    SUS_Board* board = new SUS_Board();
    SUS_UI* ui = new SUS_UI();

    if (choice == 3) {
        // إعداد الذكاء الاصطناعي ضد الذكاء الاصطناعي
        // نعطي الرموز تلقائياً (AI 1 = S, AI 2 = U)
        players[0] = new Player<char>("Smart AI 1", 'S', PlayerType::COMPUTER);
        players[1] = new Player<char>("Smart AI 2", 'U', PlayerType::COMPUTER);
    }
    else {
        // إعداد اللعب في حالة وجود إنسان واحد على الأقل
        string name1;
        char p1_sym;
        cout << "Enter Player 1 name: "; cin >> name1;

        // اختيار الرمز
        while (true) {
            cout << "Choose your symbol (S or U): ";
            cin >> p1_sym;
            p1_sym = to_upper_manual(p1_sym);
            if (p1_sym == 'S' || p1_sym == 'U') break;
            cout << RED << "Invalid choice! Enter S or U." << RESET << endl;
        }

        players[0] = new Player<char>(name1, p1_sym, PlayerType::HUMAN);

        // تحديد رمز اللاعب الثاني تلقائياً (عكس الأول)
        char p2_sym = (p1_sym == 'S') ? 'U' : 'S';

        if (choice == 2) {
            players[1] = new Player<char>("Smart AI", p2_sym, PlayerType::COMPUTER);
        } else {
            string name2;
            cout << "Enter Player 2 name: "; cin >> name2;
            players[1] = new Player<char>(name2, p2_sym, PlayerType::HUMAN);
        }
    }

    // ربط اللوحة باللاعبين
    players[0]->set_board_ptr(board);
    players[1]->set_board_ptr(board);

    // حلقة اللعب الخاصة
    Player<char>* currPlayer = players[0];

    while (!board->game_is_over(currPlayer)) {
        clear_screen_sus();
        cout << CYAN << "=== SUS Game ===" << RESET << endl;

        ui->display_colored_board(*board);

        Move<char>* move = ui->get_move(currPlayer);
        while (!board->update_board(move)) {
            move = ui->get_move(currPlayer);
        }

        // التبديل بين اللاعبين
        currPlayer = (currPlayer == players[0]) ? players[1] : players[0];
    }

    // عرض النتيجة النهائية
    clear_screen_sus();
    cout << GREEN_BG << BOLD << "    GAME OVER!    " << RESET << endl;
    ui->display_colored_board(*board);

    int s1 = board->get_score(0);
    int s2 = board->get_score(1);

    cout << "\n" << YELLOW << "Final Result:" << RESET << "\n";
    if (s1 > s2) {
        cout << BOLD << players[0]->get_name() << " Wins with " << s1 << " points!" << RESET << endl;
    } else if (s2 > s1) {
        cout << BOLD << players[1]->get_name() << " Wins with " << s2 << " points!" << RESET << endl;
    } else {
        cout << BOLD << "It's a Draw! Both have " << s1 << " points." << RESET << endl;
    }

    // تنظيف الذاكرة
    delete board;
    delete ui;
    delete players[0];
    delete players[1];

    cout << "\nPress Enter to return to menu...";
    cin.ignore(); cin.get();
}