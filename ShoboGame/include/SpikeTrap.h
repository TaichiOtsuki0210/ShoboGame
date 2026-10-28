#ifndef SPIKETRAP_H
#define SPIKETRAP_H
#include "Character.h"

class SpikeTrap : public Character
{
    public:
    bool isActive;//とげが出ているか
    float activeRange;//とげが出てくる範囲
    float activeTime;//とげが出る時間
    float spikeHeight;//とげの高さ
    SpikeTrap();
    void update(float playerX, float playerY);
    void draw(sf::RenderWindow& window) override;
    sf::FloatRect getBounds() override{
        if(isActive)
        return sf::FloatRect({X, Y-spikeHeight}, {width,spikeHeight});
        else
        return sf::FloatRect({X, Y}, {0.f, 0.f});
    }

    sf::Texture spikeTexture;
    std::optional<sf::Sprite> spikeSprite;

};

#endif