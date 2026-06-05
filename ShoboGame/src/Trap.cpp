#include<iostream>
#include "Trap.h"

using namespace std;

Trap::Trap() :Character(){
    isLethal = true;
    X = 300.f;
    Y = 400.f;
    width = 50.f;
    height = 50.f;
}

void Trap::update(){

}

void Trap::draw(sf::RenderWindow& window){

    sf::RectangleShape rect(sf::Vector2f(width,height));

    rect.setPosition(sf::Vector2f(X,Y));

    rect.setFillColor(sf::Color::Red);

    window.draw(rect);

}