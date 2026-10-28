#ifndef GROUND_H
#define GROUND_H
#include "Character.h"

class Ground : public Character
{
public:
    Ground();
    void update() override;
    void draw(sf::RenderWindow &window) override;

    sf::Texture groundTexture;
    std::optional<sf::Sprite> groundSprite;
};

#endif