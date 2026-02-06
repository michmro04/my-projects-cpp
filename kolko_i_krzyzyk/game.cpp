#include "game.h"
#include <iostream>
using namespace std;

Game::Game(){
    round = 1;
    
    //blank board
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            board[i][j] = 0;
        }
    }
}

void Game::printBoard(Player &currentPlayer){
    cout<<"Player: " << currentPlayer.printSign(currentPlayer.getId()) << endl;
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            cout<<'[';
            if(board[i][j]==0) cout << ' ';
            else if(board[i][j]==1) cout << 'X';
            else if(board[i][j]==2) cout << 'O';
            cout << ']';
        }
        cout<<endl;
    }    
}

bool Game::isCorrectMove(int index){
    if(index>=1 && index<=3) return true;
    else{
        cout<<"Invalid input!";
        return false;
    }
}

Move Game::doMove(){
    int row=0;
    int column = 0;
    do{
        cout<<"Input row (1-3): " ;
        cin >> row;
    }while(!isCorrectMove(row));
    
    do{
        cout<<"Input column (1-3): " ;
        cin >> column;
    }while(!isCorrectMove(column));
    
    Move move = {row-1, column-1};  //-1 because indexes in matrix is 0-2
    return move;
}

bool Game::updateBoard(Move move, int playerID){
    //checking if the field is available
    if(board[move.row][move.column] != 0)
        return false;
    
    board[move.row][move.column] = playerID;
    round++;
    return true;
}

bool Game::checkWin(){
    for(int i = 0; i < 3; i++){
            //checking the rows
            if(board[i][0] != 0 && board[i][0] == board[i][1] && board[i][1] == board[i][2]) return true;
            //checking the columns
            if(board[0][i] != 0 && board[0][i] == board[1][i] && board[1][i] == board[2][i])return true;
            //checking diagonals
        }
        if(board[1][1] != 0 && board[0][2]==board[1][1] && board[1][1]==board[2][0]) return true;
        if(board[1][1] != 0 && board[0][0]==board[1][1] && board[1][1]==board[2][2]) return true;
        return false;
}

bool Game::checkDraw(){
    if (round>9) return true;
    else return false;
}
