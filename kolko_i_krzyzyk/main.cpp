#include <iostream>
#include "game.h"
#include "player.h"

using namespace std;


int main(){

    Game game;
    bool isGameOver = false;

    cout<<"Gra kółko i krzyżyk"<<endl;
    Player currentPlayer;
    currentPlayer.setId(1);
    bool condition = false;

    while(!isGameOver){
        game.printBoard(currentPlayer);
 
        do{
            Move move = game.doMove();
            condition = game.updateBoard(move, currentPlayer.getId());
            if(!condition) cout << "The field is not available" << endl;
        }while (!condition);       
        
        if(game.checkWin()){
            game.printBoard(currentPlayer); // showing end state of board
            cout<<"Player " << currentPlayer.printSign(currentPlayer.getId()) << " wins!!!"<<endl;
            cout<<"Game Over"<<endl;
            break;
        }
        if(game.checkDraw()) {
            game.printBoard(currentPlayer);
            cout<< "DRAW!"<<endl; 
            break;
        }
        //changing the player
        if(currentPlayer.getId() == 1) currentPlayer.setId(2);
        else currentPlayer.setId(1);
    }
    
    return 0;
}