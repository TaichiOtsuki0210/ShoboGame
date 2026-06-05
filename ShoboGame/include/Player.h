#ifndef PLAYER_H
#define PLAYER_H
#include "Character.h"

class Player : public Character
{
public:
    void jump();
    void right();
    void left();
    void step();
    float velocityY;
    bool isGrounded;
    Player();
    void update() override;
    void draw(sf::RenderWindow& window) override;
};

#endif