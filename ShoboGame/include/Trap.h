#ifndef TRAP_H
#define TRAP_H
#include "Character.h"

class Trap : public Character
{
    public:
    bool isLethal;
    Trap();//コンストラクタ
    void update() override;
    void draw(sf::RenderWindow& window) override;

};

#endif