#ifndef GOAL_H
#define GOAL_H
#include "Character.h"

class Goal : public Character
{
    public:
    bool isGoal;
    Goal();
    void update() override;
    void draw(sf::RenderWindow& window) override;

    sf::Texture goalTexture;
    std::optional<sf::Sprite> goalSprite;
};

#endif