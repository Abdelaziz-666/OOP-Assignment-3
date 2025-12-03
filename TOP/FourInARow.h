// FourInARow.h
#ifndef FOUR_IN_A_ROW_H
#define FOUR_IN_A_ROW_H

#include "BoardGame_Classes.h"
#include <vector>
#include <iostream>

using namespace std;

// تعريفات الألوان (ANSI Codes)
#define RESET   "\033[0m"
#define RED     "\033[31m"      // للاعب X
#define BLUE    "\033[34m"      // للاعب O
#define GREEN_BG "\033[42m"     // خلفية خضراء للخلايا الفائزة
#define YELLOW  "\033[33m"      // للنصوص والرسائل
#define BOLD    "\033[1m"

class FourInARow_Board : public Board<char> {
public:
    // لتخزين إحداثيات الخلايا الأربعة الفائزة (صف، عمود)
    vector<pair<int, int>> winning_cells;

    FourInARow_Board();
    ~FourInARow_Board();

    bool update_board(Move<char>* move) override;
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override;
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;

    int get_available_row(int col) const;
};

class FourInARow_UI : public UI<char> {
public:
    FourInARow_UI();

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
    Move<char>* get_move(Player<char>* player) override;

    // دالة عرض مخصصة بالألوان (بديلة عن الموجودة في الـ Framework)
    void display_colored_board(FourInARow_Board& board);

private:
    int minimax(FourInARow_Board& board, int depth, bool isMaximizing, char cpuSymbol, char humanSymbol, int alpha, int beta);
    int evaluate_board(FourInARow_Board& board, char symbol);
    int count_sequences(const vector<vector<char>>& b, char symbol, int length);
};

// دالة التشغيل
void playFourInARow();

#endif