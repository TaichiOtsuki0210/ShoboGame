#ifndef PARTICLE_H
#define PARTICLE_H
#include <SFML/Graphics.hpp>

class Particle
{
    public:
    float X, Y;
    float vx, vy;
    float lifeTime;//死亡してからリスするための時間
    sf::Color particleColor;
    float width = 10.f;
    float height = 10.f;

    Particle(float x, float y, float vx, float vy, sf::Color color);
    void update();
    void draw(sf::RenderWindow &window);
    bool isAlive() const{ return lifeTime > 0.f;}

};

#endif