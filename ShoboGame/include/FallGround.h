#ifndef FALLGROUND_H
#define FALLGROUND_H
#include "Character.h"

class FallGround : public Character
{
public:
    bool isFalling;
    float fallTimer;
    float fallSpeed;
    FallGround();
    void update() override;
    void draw(sf::RenderWindow &window) override;

    sf::Texture fallTexture;
    std::optional<sf::Sprite> fallSprite;
};

#endif