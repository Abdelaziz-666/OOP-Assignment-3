#pragma once
#include "BoardGame_Classes.h"
#include <vector>
#include <string>

class NumTicTacToeBoard : public Board<int> {
public:
    NumTicTacToeBoard();

    bool update_board(Move<int>* move) override;
    bool is_win(Player<int>* player) override;
    bool is_lose(Player<int>* player) override;
    bool is_draw(Player<int>* player) override;
    bool game_is_over(Player<int>* player) override;

private:
    std::vector<int> used_numbers;
};


class NumPlayer : public Player<int> {
public:
    NumPlayer(std::string n, const std::vector<int>& nums, Board<int>* b);

    std::vector<int>& get_allowed_numbers();

private:
    std::vector<int> allowed_numbers;
};

class NumTicTacToeUI : public UI<int> {
public:
    NumTicTacToeUI();

    Move<int>* get_move(Player<int>* player) override;
    Player<int>* create_player(std::string& name, int symbol, PlayerType type) override;
};

void playNumericalTTT();
