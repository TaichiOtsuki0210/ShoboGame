#ifndef PARTICLEMANAGER_H
#define PARTICLEMANAGER_H
#include "Particle.h"
#include <vector>
#include <SFML/Graphics.hpp>

class ParticleManager 
{
    public:
    std::vector<Particle> particles;

    void spawn(float x, float y);
    void update();
    void draw(sf::RenderWindow& window);

};

#endif