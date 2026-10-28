#include<iostream>
#include <cmath>
#include "Ground.h"

using namespace std;

//コンストラクタ
Ground::Ground() :Character(){
    width = 128.f;
    height =128.f;

    //画像読み込み
    if(groundTexture.loadFromFile("assets/images/ground.png")){
        groundTexture.setRepeated(true);//地面の繰り返し設定
        groundSprite.emplace(groundTexture);
    }
}

void Ground::update(){

}

void Ground::draw(sf::RenderWindow& window)
{
    if (groundSprite)
    {
        // テクスチャを繰り返してwidthをカバー
        groundSprite->setTextureRect(sf::IntRect(
            {0, 0},
            {(int)(width * groundTexture.getSize().x / height), 
             (int)groundTexture.getSize().y}
        ));
        
        float scale = height / groundTexture.getSize().y;
        groundSprite->setScale({scale, scale});
        groundSprite->setPosition({X, Y});
        window.draw(*groundSprite);
    }
}