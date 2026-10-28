#include "ParticleManager.h"
#include <cmath>
#include <algorithm>

void ParticleManager::spawn(float x, float y){
    for(int i = 0; i < 8; i++){
        float angle = i * 45.f * 3.14159f /180.f;
        float speed = 5.f;
        particles.push_back(Particle(x,y,
        cos(angle) * speed,
        sin(angle) * speed,
        sf::Color::Red));
    }
}

void ParticleManager::update(){
    for(auto &p :particles)
    p.update();

    //死んだ粒子を削除
    particles.erase(
        remove_if(particles.begin(), particles.end(),
    [](const Particle &p ) {return !p.isAlive();}),
    particles.end()
    );
}

void ParticleManager::draw(sf::RenderWindow& window){
    for(auto &p :particles)
    p.draw(window);
}