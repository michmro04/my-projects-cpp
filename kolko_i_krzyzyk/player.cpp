#include "player.h"

Player::Player(){}

void Player::setId(int id)
    { 
        this->id = id;
    }

int Player::getId() const 
    {
        return id;
    }

char Player::printSign(int id){
    if(id==1) return 'X';
    else return 'O';
}