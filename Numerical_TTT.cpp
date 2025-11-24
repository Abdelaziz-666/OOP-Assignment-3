#include "Numerical_TTT.h"
#include <iostream>
#include <algorithm>
using namespace std;

void playNumericalTTT() {
    NumTicTacToeBoard board;
    NumTicTacToeUI ui;

    Player<int>* players[2];

    string name;
    int type_choice;

    cout << "Enter name for Player 1: ";
    cin >> name;
    cout << "Is Player 1 \n1. Human \n2. Computer ";
    cin >> type_choice;
    PlayerType p1_type = (type_choice == 2 ? PlayerType::AI : PlayerType::HUMAN);
    players[0] = new NumPlayer(name, { 1,3,5,7,9 }, &board); 

    cout << "Enter name for Player 2: ";
    cin >> name;
    cout << "Is Player 2 \n1. Human \n2. Computer ";
    cin >> type_choice;
    PlayerType p2_type = (type_choice == 2 ? PlayerType::AI : PlayerType::HUMAN);
    players[1] = new NumPlayer(name, { 2,4,6,8 }, &board);

    GameManager<int> game(&board, players, &ui);
    game.run();

    delete players[0];
    delete players[1];
}


NumTicTacToeBoard::NumTicTacToeBoard() : Board<int>(3, 3) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = 0;
    used_numbers.clear();
}

bool NumTicTacToeBoard::update_board(Move<int>* move) {
    int x = move->get_x();
    int y = move->get_y();
    int num = move->get_symbol();

    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (board[x][y] != 0) return false;
    if (find(used_numbers.begin(), used_numbers.end(), num) != used_numbers.end()) return false;

    board[x][y] = num;
    used_numbers.push_back(num);
    n_moves++;
    return true;
}

bool NumTicTacToeBoard::is_win(Player<int>* player) {
    auto check_line = [&](int a, int b, int c) {
        int v1 = board[a / 3][a % 3], v2 = board[b / 3][b % 3], v3 = board[c / 3][c % 3];
        if (v1 != 0 && v2 != 0 && v3 != 0) return v1 + v2 + v3 == 15;
        return false;
        };

    int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };

    for (auto& line : lines)
        if (check_line(line[0], line[1], line[2])) return true;
    return false;
}

bool NumTicTacToeBoard::is_lose(Player<int>* player) { return false; }
bool NumTicTacToeBoard::is_draw(Player<int>* player) { return n_moves >= 9 && !is_win(player); }
bool NumTicTacToeBoard::game_is_over(Player<int>* player) { return is_win(player) || is_draw(player); }

NumPlayer::NumPlayer(std::string n, const std::vector<int>& nums, Board<int>* b)
    : Player<int>(n, 0, PlayerType::HUMAN), allowed_numbers(nums) {
    set_board_ptr(b);
}

std::vector<int>& NumPlayer::get_allowed_numbers() { return allowed_numbers; }

NumTicTacToeUI::NumTicTacToeUI() : UI<int>("Welcome to Numerical Tic-Tac-Toe, If you collect 15 you will win!", 3) {}

Move<int>* NumTicTacToeUI::get_move(Player<int>* player) {
    int x, y, num;
    NumPlayer* np = dynamic_cast<NumPlayer*>(player);
    if (!np) return nullptr;

    bool isAI = (np->get_allowed_numbers()[0] % 2 == 0); 

    if (!isAI) { 
        while (true) {
            cout << player->get_name() << "'s turn. Allowed numbers: ";
            for (int n : np->get_allowed_numbers()) cout << n << " ";
            cout << "\nEnter row, column, and number: ";
            cin >> x >> y >> num;
            auto it = find(np->get_allowed_numbers().begin(), np->get_allowed_numbers().end(), num);
            if (it != np->get_allowed_numbers().end()) {
                np->get_allowed_numbers().erase(it); 
                break;
            }
            cout << "Invalid number! Try again.\n";
        }
    }
    else { // AI moves
        num = np->get_allowed_numbers()[0];
        np->get_allowed_numbers().erase(np->get_allowed_numbers().begin());
        auto b = np->get_board_ptr()->get_board_matrix();
        bool placed = false;
        for (int i = 0; i < 3 && !placed; i++)
            for (int j = 0; j < 3 && !placed; j++)
                if (b[i][j] == 0) { x = i; y = j; placed = true; }
        cout << player->get_name() << " (AI) plays " << num << " at " << x << "," << y << "\n";
    }

    return new Move<int>(x, y, num);
}

Player<int>* NumTicTacToeUI::create_player(std::string& name, int symbol, PlayerType type) {
    vector<int> nums;
    if (symbol % 2 == 1) nums = { 1,3,5,7,9 };
    else nums = { 2,4,6,8 };
    return new NumPlayer(name, nums, nullptr);
}
