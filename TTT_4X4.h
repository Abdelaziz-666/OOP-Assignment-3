#pragma once
#include <iostream>
#include <vector>
#include "BoardGame_Classes.h"
using namespace std;

class TTT4_Board : public Board<char> {
public:
    static const char blank_symbol = '.';
    TTT4_Board();

    // Move a token internally
    bool move_token(int from_x, int from_y, int to_x, int to_y, char symbol);

    bool update_board(Move<char>* move) override;
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override;
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;

private:
    void init_start_positions();
};

class TTT4_UI : public UI<char> {
public:
    TTT4_UI();
    Move<char>* get_move(Player<char>* player) override;
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
};

void playTTT4x4();
