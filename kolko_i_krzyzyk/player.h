#ifndef PLAYER_H
#define PLAYER_H

class Player{
    private:
        int id; //1 for X, 2 for O
    public:
        Player(); 
        void setId(int id);
        int getId() const;
        char printSign(int id);
};
#endif