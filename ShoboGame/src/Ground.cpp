#include<iostream>
#include "Ground.h"

using namespace std;

Ground::Ground() :Character(){
    width = 100.f;
    height = 30.f;
}

void Ground::update(){

}

void Ground::draw(sf::RenderWindow& window){

    sf::RectangleShape rect(sf::Vector2f(width,height));

    rect.setPosition(sf::Vector2f(X,Y));

    rect.setFillColor(sf::Color::Green);

    window.draw(rect);

}