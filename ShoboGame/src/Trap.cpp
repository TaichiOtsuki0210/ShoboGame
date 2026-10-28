#include <iostream>
#include "Trap.h"

using namespace std;

Trap::Trap() : Character()
{
    isLethal = true;
    X = 300.f;
    Y = 400.f;
    width = 50.f;
    height = 50.f;
    trapColor = sf::Color::Red;
}

void Trap::update()
{
}

void Trap::draw(sf::RenderWindow &window)
{

    if (trapSprite)
    {
        int tileSize = height;
        int texW = trapTexture.getSize().x;
        int texH = trapTexture.getSize().y;
        float scale = (float)tileSize / texW;

        trapSprite->setScale({scale, scale});
        trapSprite->setPosition({X, Y});
        window.draw(*trapSprite);
    }
}

void Trap::loadTexture(const sf::Color &color)
{
    string path = "assets/images/trap_red.png";
    if (color == sf::Color::Green)
        path = "assets/images/ground.png";

    if (trapTexture.loadFromFile(path))
    {
        trapTexture.setRepeated(true);
        trapSprite.emplace(trapTexture);
    }
}