#include<iostream>
#include "Goal.h"

using namespace std;

Goal::Goal() :Character(){
    isGoal = true;
    width = 70.f;
    height = 100.f;

}

void Goal::update(){

}

void Goal::draw(sf::RenderWindow& window){

    sf::RectangleShape rect(sf::Vector2f(width,height));

    rect.setPosition(sf::Vector2f(X,Y));

    rect.setFillColor(sf::Color::Yellow);

    window.draw(rect);

}