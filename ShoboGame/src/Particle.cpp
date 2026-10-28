#include <iostream>
#include "Particle.h"
#include <SFML/Graphics.hpp>

using namespace std;

Particle::Particle(float x, float y, float vx, float vy, sf::Color color)
{
    X = x;
    Y = y;
    this->vx = vx;
    this->vy = vy;
    lifeTime = 0.8f;
}

void Particle::update()
{
    X += vx;
    Y += vy;
    lifeTime -= 0.05f;
}

void Particle::draw(sf::RenderWindow &window)
{
    sf::RectangleShape rect(sf::Vector2f(width,height)); // 弾ける小さな丸
    rect.setPosition({X, Y});
    
    // lifetimeに応じて透明度を変化させる
    uint8_t alpha = static_cast<uint8_t>(lifeTime * 255.f);
    rect.setFillColor(sf::Color(0, 0, 255, alpha));  // 青・透明度付き

    window.draw(rect);
}