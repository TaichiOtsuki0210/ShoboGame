#include <iostream>
#include "NomalEnemy.h"

using namespace std;

NomalEnemy::NomalEnemy() : Character()
{
    speed = 5.f;
    moveRange = 200.f;
    startX = 700.f;
    movingRight = true;
    width = 50.f;
    height = 50.f;

    if (texture.loadFromFile("assets/images/enemy.png"))
    {
        sprite.emplace(texture);
        sprite->setScale({width / (float)texture.getSize().x,
                          height / (float)texture.getSize().y});
    }
    prevX = X;
}
void NomalEnemy::update()
{
    // 左右の往復移動（startX ± moveRange）
    if (movingRight)
    {
        X += speed;
        if (X > startX + moveRange)
            movingRight = false;
    }
    else
    {
        X -= speed;
        if (X < startX - moveRange)
            movingRight = true;
    }

    // 向きの判定
    if (X > prevX)
        facingRight = true;
    else if (X < prevX)
        facingRight = false;
    prevX = X;
}
void NomalEnemy::draw(sf::RenderWindow &window)
{

    if (!sprite)
        return;
    float sx = width / (float)texture.getSize().x;
    float sy = height / (float)texture.getSize().y;
    if (facingRight)
    {
        sprite->setScale({sx, sy});
        sprite->setPosition({X, Y});
    }
    else
    {
        // 左向きは反転。原点がずれるので幅の分だけ右へ寄せる
        sprite->setScale({-sx, sy});
        sprite->setPosition({X + width, Y});
    }
    window.draw(*sprite);
}