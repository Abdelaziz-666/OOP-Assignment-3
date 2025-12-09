#ifndef ULTIMATE_TTT_H
#define ULTIMATE_TTT_H

#include "BoardGame_Classes.h"
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Ultimate_Board : public Board<char> {
public:
    Ultimate_Board();
    bool update_board(Move<char>* move) override;
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override;
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;

    // Helper to check validity (now returns an error code for better UI)
    // 0: Valid, 1: Out of Bounds, 2: Occupied, 3: Wrong Mini-Board, 4: Closed Board
    int validate_move(int x, int y);

    pair<int, int> get_next_active_board() const { return {next_active_row, next_active_col}; }
    char get_winner_symbol(); 

private:
    char mini_board_status[3][3];
    int next_active_row;
    int next_active_col;
    char check_mini_board_win(int mini_r, int mini_c);
};

class Ultimate_UI : public UI<char> {
public:
    Ultimate_UI() : UI<char>("Welcome to Ultimate Tic-Tac-Toe", 3) {}
    Move<char>* get_move(Player<char>* player) override;
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
    void display_board_matrix(const vector<vector<char>>& matrix) const override;
};

void playUltimateTTT();

#endif 