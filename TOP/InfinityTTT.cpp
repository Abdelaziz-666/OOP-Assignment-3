#include "InfinityTTT.h"
#include <iostream>
#include <algorithm> // لاستخدام max و min

using namespace std;

// دالة مسح الشاشة (تعمل على جميع الأنظمة)
void clear_screen_inf() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[1;1H";
#endif
}

// ==========================================
// Implementation of InfinityTTT_Board
// ==========================================

InfinityTTT_Board::InfinityTTT_Board() : Board<char>(3, 3) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            board[i][j] = ' ';
        }
    }
}

InfinityTTT_Board::~InfinityTTT_Board() {}

bool InfinityTTT_Board::update_board(Move<char>* move) {
    int r = move->get_x();
    int c = move->get_y();
    char s = move->get_symbol(); // الرموز ثابتة X و O

    // التحقق من صحة المكان (داخل الحدود وفارغ)
    if (r < 0 || r >= rows || c < 0 || c >= columns || board[r][c] != ' ') {
        return false;
    }

    // منطق الحذف (FIFO): إذا وصل عدد القطع لـ 3، نحذف الأقدم قبل إضافة الجديد
    if (s == 'X' || s == 'x') {
        if (x_moves.size() >= 3) {
            pair<int, int> old = x_moves.front();
            x_moves.pop_front();
            board[old.first][old.second] = ' ';
        }
        x_moves.push_back({r, c});
    } else {
        if (o_moves.size() >= 3) {
            pair<int, int> old = o_moves.front();
            o_moves.pop_front();
            board[old.first][old.second] = ' ';
        }
        o_moves.push_back({r, c});
    }

    // وضع الرمز الجديد
    board[r][c] = s;
    n_moves++;
    return true;
}

pair<int, int> InfinityTTT_Board::get_next_to_disappear(char symbol) {
    if ((symbol == 'X' || symbol == 'x') && x_moves.size() >= 3) return x_moves.front();
    if ((symbol == 'O' || symbol == 'o') && o_moves.size() >= 3) return o_moves.front();
    return {-1, -1};
}

bool InfinityTTT_Board::is_win(Player<char>* player) {
    char s = player->get_symbol();
    winning_cells.clear();

    // فحص الصفوف
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
            winning_cells = {{i,0}, {i,1}, {i,2}};
            return true;
        }
    }
    // فحص الأعمدة
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) {
            winning_cells = {{0,i}, {1,i}, {2,i}};
            return true;
        }
    }
    // فحص الأقطار
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
        winning_cells = {{0,0}, {1,1}, {2,2}};
        return true;
    }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        winning_cells = {{0,2}, {1,1}, {2,0}};
        return true;
    }

    return false;
}

bool InfinityTTT_Board::is_lose(Player<char>* player) { return false; }

bool InfinityTTT_Board::is_draw(Player<char>* player) {
    return false; // لا يوجد تعادل بامتلاء اللوحة في هذه اللعبة
}

bool InfinityTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player);
}

// ==========================================
// Implementation of InfinityTTT_UI
// ==========================================

InfinityTTT_UI::InfinityTTT_UI() : UI<char>("", 0) {}

Player<char>* InfinityTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

void InfinityTTT_UI::display_colored_board(InfinityTTT_Board& b, char currentSymbol) {
    vector<vector<char>> matrix = b.get_board_matrix();
    pair<int, int> to_fade = b.get_next_to_disappear(currentSymbol);

    cout << "\n";
    cout << CYAN << "     0   1   2" << RESET << "\n";
    cout << BLUE << "   ╔═══╤═══╤═══╗" << RESET << "\n";

    for (int i = 0; i < 3; ++i) {
        cout << CYAN << " " << i << " " << RESET << BLUE << "║" << RESET;
        for (int j = 0; j < 3; ++j) {
            char cell = matrix[i][j];

            bool isWin = false;
            for(auto p : b.winning_cells) if(p.first == i && p.second == j) isWin = true;

            bool isFading = (i == to_fade.first && j == to_fade.second);

            cout << " ";
            if (isWin) {
                cout << GREEN_BG << BOLD << cell << RESET;
            } else if (isFading) {
                cout << "\033[90m" << cell << RESET; // رمادي (باهت)
            } else if (cell == 'X') {
                cout << RED << BOLD << cell << RESET;
            } else if (cell == 'O') {
                cout << BLUE << BOLD << cell << RESET;
            } else {
                cout << " ";
            }
            cout << " ";

            if (j < 2) cout << BLUE << "│" << RESET;
        }
        cout << BLUE << "║" << RESET << "\n";
        if (i < 2) cout << "   " << BLUE << "╟───┼───┼───╢" << RESET << "\n";
    }
    cout << "   " << BLUE << "╚═══╧═══╧═══╝" << RESET << "\n";

    if (to_fade.first != -1) {
        cout << "\n" << YELLOW << "Warning: The piece marked in "
             << "\033[90m" << "GRAY" << YELLOW
             << " will disappear on your next move!" << RESET << "\n";
    }
}

Move<char>* InfinityTTT_UI::get_move(Player<char>* player) {
    InfinityTTT_Board* board = (InfinityTTT_Board*)player->get_board_ptr();

    if (player->get_type() == PlayerType::HUMAN) {
        int r, c;
        while (true) {
            cout << "Player " << BOLD << player->get_name() << RESET
                 << " (" << (player->get_symbol() == 'X' ? RED : BLUE) << player->get_symbol() << RESET
                 << "), enter row and column (e.g., 1 1): ";
            cin >> r >> c;

            if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); continue; }

            if (r >= 0 && r < 3 && c >= 0 && c < 3 && board->get_board_matrix()[r][c] == ' ') {
                return new Move<char>(r, c, player->get_symbol());
            }
            cout << RED << "Invalid move! Cell busy or out of range." << RESET << "\n";
        }
    } else {
        // AI Logic
        cout << YELLOW << player->get_name() << " is thinking..." << RESET << "\n";

        char cpuSymbol = player->get_symbol();
        char humanSymbol = (cpuSymbol == 'X') ? 'O' : 'X';

        int bestScore = -1000000;
        Move<char>* bestMove = nullptr;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board->get_board_matrix()[i][j] == ' ') {
                    InfinityTTT_Board simBoard = *board;
                    Move<char> m(i, j, cpuSymbol);
                    simBoard.update_board(&m);

                    int score = minimax(simBoard, 6, false, cpuSymbol, humanSymbol);
                    if (score > bestScore) {
                        bestScore = score;
                        if (bestMove) delete bestMove;
                        bestMove = new Move<char>(i, j, cpuSymbol);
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

int InfinityTTT_UI::evaluate_board(InfinityTTT_Board& board, char symbol) { return 0; }

int InfinityTTT_UI::minimax(InfinityTTT_Board& board, int depth, bool isMaximizing, char cpuSymbol, char humanSymbol) {
    Player<char> cpu("CPU", cpuSymbol, PlayerType::COMPUTER);
    Player<char> human("Human", humanSymbol, PlayerType::HUMAN);

    if (board.is_win(&cpu)) return 100 + depth;
    if (board.is_win(&human)) return -100 - depth;
    if (depth == 0) return 0;

    if (isMaximizing) {
        int maxEval = -1000000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board.get_board_matrix()[i][j] == ' ') {
                    InfinityTTT_Board temp = board;
                    Move<char> m(i, j, cpuSymbol);
                    temp.update_board(&m);

                    int eval = minimax(temp, depth - 1, false, cpuSymbol, humanSymbol);
                    maxEval = max(maxEval, eval); // استخدام std::max
                }
            }
        }
        return (maxEval == -1000000) ? 0 : maxEval;
    } else {
        int minEval = 1000000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board.get_board_matrix()[i][j] == ' ') {
                    InfinityTTT_Board temp = board;
                    Move<char> m(i, j, humanSymbol);
                    temp.update_board(&m);

                    int eval = minimax(temp, depth - 1, true, cpuSymbol, humanSymbol);
                    minEval = min(minEval, eval); // استخدام std::min
                }
            }
        }
        return (minEval == 1000000) ? 0 : minEval;
    }
}

// ==========================================
// Main Game Loop
// ==========================================

void playInfinityTTT() {
    clear_screen_inf();
    int choice;
    cout << CYAN << "=== " << BOLD << "Infinity Tic-Tac-Toe (Game 11)" << RESET << CYAN << " ===\n" << RESET;
    cout << "Each player has max 3 pieces.\nOn the 4th move, your oldest piece disappears!\n\n";
    cout << "1. Human vs Human\n";
    cout << "2. Human vs Smart AI\n";
    cout << "3. Smart AI vs Smart AI\n"; // الخيار الجديد
    cout << "Enter choice: ";
    cin >> choice;

    Player<char>* players[2];
    InfinityTTT_Board* board = new InfinityTTT_Board();
    InfinityTTT_UI* ui = new InfinityTTT_UI();

    if (choice == 3) {
        // AI vs AI Setup
        players[0] = new Player<char>("Smart AI 1", 'X', PlayerType::COMPUTER);
        players[1] = new Player<char>("Smart AI 2", 'O', PlayerType::COMPUTER);
    }
    else {
        // Human Setup (for P1)
        string name1;
        cout << "Enter Player 1 name (X): "; cin >> name1;
        players[0] = new Player<char>(name1, 'X', PlayerType::HUMAN);

        // P2 Setup (Human or AI)
        if (choice == 2) {
            players[1] = new Player<char>("Infinity AI", 'O', PlayerType::COMPUTER);
        } else {
            string name2;
            cout << "Enter Player 2 name (O): "; cin >> name2;
            players[1] = new Player<char>(name2, 'O', PlayerType::HUMAN);
        }
    }

    players[0]->set_board_ptr(board);
    players[1]->set_board_ptr(board);

    Player<char>* currPlayer = players[0];

    while (true) {
        clear_screen_inf();
        cout << CYAN << "=== Infinity Tic-Tac-Toe ===" << RESET << endl;

        // تمرير رمز اللاعب الحالي للـ UI
        ui->display_colored_board(*board, currPlayer->get_symbol());

        Move<char>* move = ui->get_move(currPlayer);
        while (!board->update_board(move)) {
            move = ui->get_move(currPlayer);
        }

        if (board->is_win(currPlayer)) {
            clear_screen_inf();
            cout << GREEN_BG << BOLD << "    GAME OVER!    " << RESET << endl;
            ui->display_colored_board(*board, ' '); // ' ' عشان مفيش قطعة تختفي في شاشة الفوز
            cout << YELLOW << BOLD << currPlayer->get_name() << " Wins!" << RESET << endl;
            break;
        }

        // التبديل
        currPlayer = (currPlayer == players[0]) ? players[1] : players[0];
    }

    // تنظيف الذاكرة
    delete board;
    delete ui;
    delete players[0];
    delete players[1];

    cout << "\nPress Enter to return to menu...";
    cin.ignore(); cin.get();
}