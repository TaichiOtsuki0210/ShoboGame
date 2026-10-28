#include <iostream>
#include "SpikeTrap.h"

using namespace std;

SpikeTrap::SpikeTrap() : Character()
{
    isActive = false;
    activeRange = 100.f;
    activeTime = 1.f;
    spikeHeight = 30.f;
    width = 50.f;
    height = 20.f;

    if(spikeTexture.loadFromFile("assets/images/spike_trap.png"))
        {
            spikeSprite.emplace(spikeTexture);
        }
}

void SpikeTrap::update(float playerX, float playerY)
{

    float distX = abs(playerX - X);
    float distY = abs(playerY - Y);

    if (distX < activeRange && distY < activeRange)
    {
        isActive = true;
    }
    else
    {
        isActive = false;
    }
}

void SpikeTrap::draw(sf::RenderWindow &window)
{
    if (isActive && spikeSprite)
    {
        int tileSize = height;
        int texW = spikeTexture.getSize().x;
        int texH = spikeTexture.getSize().y;
        float scale = (float)tileSize / texW;

        spikeSprite->setScale({scale, scale});
        spikeSprite->setPosition(sf::Vector2f(X, Y - spikeHeight));
        window.draw(*spikeSprite);
    }
}