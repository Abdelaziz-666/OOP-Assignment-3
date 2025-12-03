#ifndef SUS_GAME_H
#define SUS_GAME_H

#include "BoardGame_Classes.h"
#include <vector>
#include <iostream>
#include <string>

using namespace std;

// تعريفات الألوان (ANSI Codes)
#define RESET   "\033[0m"
#define RED     "\033[31m"      // للاعب S
#define BLUE    "\033[34m"      // للاعب U
#define GREEN_BG "\033[42m"     // للخلايا الفائزة (اختياري)
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

class SUS_Board : public Board<char> {
private:
    int scores[2] = {0, 0}; // [0] للاعب الأول، [1] للاعب الثاني

    // دالة مساعدة لحساب النقاط
    int count_new_sus(int r, int c, char symbol);

public:
    SUS_Board();
    ~SUS_Board();

    bool update_board(Move<char>* move) override;

    // شروط نهاية اللعبة والفوز
    bool is_win(Player<char>* player) override;
    bool is_lose(Player<char>* player) override;
    bool is_draw(Player<char>* player) override;
    bool game_is_over(Player<char>* player) override;

    // دوال مساعدة (Getters)
    int get_score(int playerIndex) const { return scores[playerIndex]; }

    // نحتاج هذه الدالة لمعرفة دور من حالياً (0 أو 1)
    int get_n_moves() const { return n_moves; }
};

class SUS_UI : public UI<char> {
public:
    SUS_UI();

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
    Move<char>* get_move(Player<char>* player) override;

    // دالة لعرض اللوحة والنقاط
    void display_colored_board(SUS_Board& board);

private:
    // دوال الذكاء الاصطناعي
    int minimax(SUS_Board& board, int depth, bool isMaximizing, char currentSym, char opponentSym);
    int evaluate_board(SUS_Board& board);
};

// دالة التشغيل الرئيسية التي ستستدعيها في القائمة
void playSUSGame();

#endif