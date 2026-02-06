#ifndef GAME_H
#define GAME_H
#include "player.h"

struct Move
{
    int row;
    int column;
};

class Game{
    private:
        int board[3][3] = {0};
        int round = 0;
        Player playerX; 
        Player playerO;

    public:
        Game();
        void printBoard(Player &currentPlayer);
        bool isCorrectMove(int index);
        Move doMove();
        bool updateBoard(Move move, int playerID);
        bool checkWin();
        bool checkDraw();
};
#endif