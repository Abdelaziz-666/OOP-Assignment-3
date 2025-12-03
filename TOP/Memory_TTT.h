#ifndef MEMORY_TTT_H
#define MEMORY_TTT_H

#include "BoardGame_classes.h"
#include <vector>
#include <iostream>

using namespace std;

// ===== Memory Board =====
class MemoryBoard : public Board<char> {
    vector<vector<char>> hidden_board; // البورد الحقيقي
public:
    MemoryBoard();

    bool update_board(Move<char>* move) override;
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override;
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;

    vector<vector<char>> get_hidden_board() const { return hidden_board; }
};

// ===== Memory UI =====
class MemoryUI : public UI<char> {
public:
    MemoryUI(int cell_width = 3);
    Move<char>* get_move(Player<char>* player) override;
    Player<char>* create_player(std::string& name, char symbol, PlayerType type);
    Player<char>** setup_players();
};

// ===== playMemoryTTT =====
void playMemoryTTT();

#endif
