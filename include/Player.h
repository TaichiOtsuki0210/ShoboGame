#ifndef PLATER_H
#define PLAYER_H

class Player
{
public:
    float X, Y;
    void jump() ;
    void right() ;
    void left();
    void step();
};

#endif