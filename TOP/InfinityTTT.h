// InfinityTTT.h
#ifndef INFINITY_TTT_H
#define INFINITY_TTT_H

#include "BoardGame_Classes.h"
#include <vector>
#include <iostream>
#include <deque> // نستخدم Deque عشان سهولة الحذف من الأول والإضافة في الآخر

using namespace std;

// تعريفات الألوان
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"
#define GREEN_BG "\033[42m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

class InfinityTTT_Board : public Board<char> {
private:
    // طوابير لتخزين أماكن حركات اللاعبين (FIFO: First In, First Out)
    // كل عنصر عبارة عن زوج (صف، عمود)
    deque<pair<int, int>> x_moves;
    deque<pair<int, int>> o_moves;

public:
    // لتخزين الخلايا الفائزة للتلوين
    vector<pair<int, int>> winning_cells;

    InfinityTTT_Board();
    ~InfinityTTT_Board();

    bool update_board(Move<char>* move) override;
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override;
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;

    // دالة مساعدة لمعرفة الحركة القادمة التي ستختفي (للـ UI)
    pair<int, int> get_next_to_disappear(char symbol);
};

class InfinityTTT_UI : public UI<char> {
public:
    InfinityTTT_UI();

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
    Move<char>* get_move(Player<char>* player) override;

    // دالة العرض المخصصة بالألوان
    void display_colored_board(InfinityTTT_Board& board, char currentSymbol);

private:
    int minimax(InfinityTTT_Board& board, int depth, bool isMaximizing, char cpuSymbol, char humanSymbol);
    int evaluate_board(InfinityTTT_Board& board, char symbol);
};

// دالة التشغيل الرئيسية
void playInfinityTTT();

#endif