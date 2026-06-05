#include <iostream>
#include "Character.h"
#include <SFML/Graphics.hpp>

using namespace std;

void Character::update()
{
}

void Character::draw(sf::RenderWindow &window)
{
}

Character::~Character()
{
}

sf::FloatRect Character::getBounds()
{
    sf::FloatRect rect({X, Y}, {width, height});

    return rect;
}
