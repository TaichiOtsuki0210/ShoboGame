#include<iostream>
#include "Goal.h"

using namespace std;

Goal::Goal() :Character(){
    isGoal = true;
    width = 70.f;
    height = 100.f;

    if(goalTexture.loadFromFile("assets/images/goal.png")){
        goalTexture.setRepeated(true);
        goalSprite.emplace(goalTexture);
    }

}

void Goal::update(){

}

void Goal::draw(sf::RenderWindow& window){

    if (goalSprite)
    {
        int tileSize = height;
        int texW = goalTexture.getSize().x;
        int texH = goalTexture.getSize().y;
        float scale = (float)tileSize / texW;

        goalSprite->setScale({scale, scale});
        goalSprite->setPosition({X, Y});
        window.draw(*goalSprite);
    }

}