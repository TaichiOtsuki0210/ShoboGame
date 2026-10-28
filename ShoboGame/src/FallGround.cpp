#include <iostream>
#include "FallGround.h"

using namespace std;

FallGround::FallGround() : Character()
{
    isFalling = false;
    fallTimer = 1.0f;
    fallSpeed = 18.f;

    // 画像読み込み
    if (fallTexture.loadFromFile("assets/images/ground.png"))
    {
        fallTexture.setRepeated(true);
        fallSprite.emplace(fallTexture);
    }
}

void FallGround::update()
{
    if (isFalling)
        Y += fallSpeed;
}

void FallGround::draw(sf::RenderWindow &window)
{

    if (fallSprite)
    {
        int tileSize = height;
        int texW = fallTexture.getSize().x;
        int texH = fallTexture.getSize().y;
        float scale = (float)tileSize / texW;

        int tileCount = (int)(width / tileSize);
        for (int i = 0; i < tileCount; i++)
        {
            fallSprite->setScale({scale, scale});
            fallSprite->setPosition({X + i * tileSize, Y});
            window.draw(*fallSprite);
        }
    }
}