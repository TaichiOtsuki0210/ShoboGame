#ifndef NOMALENEMY_H
#define NOMALENEMY_H
#include "Character.h"
#include <SFML/Graphics.hpp>
#include <optional>

class NomalEnemy : public Character
{
public:
    float speed;
    float moveRange;
    float startX;
    bool movingRight;
    NomalEnemy();
    void update() override;
    void draw(sf::RenderWindow &window) override;

    sf::Texture texture;
    std::optional<sf::Sprite> sprite;
    float prevX = 0.f;
    bool facingRight = true;
};

#endif