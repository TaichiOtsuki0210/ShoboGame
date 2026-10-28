#ifndef TRAP_H
#define TRAP_H
#include "Character.h"

class Trap : public Character
{
    public:
    bool isLethal;
    sf::Color trapColor;
    Trap();//コンストラクタ
    void update() override;
    void draw(sf::RenderWindow& window) override;

    sf::Texture trapTexture;
    std::optional<sf::Sprite> trapSprite;
    void loadTexture(const sf::Color& color);

};

#endif