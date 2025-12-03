#ifndef TTT_5X5_H
#define TTT_5X5_H

#include "BoardGame_Classes.h"
#include <vector>
#include <cstdlib>
#include <ctime>

class TTT5x5_Board : public Board<char> {
public:
    TTT5x5_Board();

    bool update_board(Move<char>* move) override;
    bool is_win(Player<char>* p) override;
    bool is_lose(Player<char>* p) override;
    bool is_draw(Player<char>* p) override;
    bool game_is_over(Player<char>* p) override;

    int count_sequences(char s);
};


// ======================= UI ==========================
class TTT5x5_UI : public UI<char> {
public:
    TTT5x5_UI();

    Move<char>* get_move(Player<char>* player) override;
    Player<char>* create_player(std::string& name, char symbol, PlayerType type) override;
};


// ======================= Game Runner =================
void playTTT5x5();

#endif
