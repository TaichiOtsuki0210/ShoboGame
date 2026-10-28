#ifndef PLAYER_H
#define PLAYER_H
#include "Character.h"

class Player : public Character
{
public:
    //プレイヤーの通常の動き
    void jump();
    void right();
    void left();
    void step();
    float velocityY;
    bool isGrounded;
    Player();
    void update() override;
    void draw(sf::RenderWindow& window) override;

    //アニメーションの追加
    sf::Texture texture;
    sf::Texture idleTexture;
    sf::Texture jumpTexture;
    std::optional<sf::Sprite> sprite;
    int animFrame;
    float animTimer;  //アニメーションタイマー
    float animSpeed;  //フレーム切り替え
    bool facingRight; //向き
    int frameWidth;  //1フレームの幅
    int frameHeight;  //1フレームの高さ
    bool isMoving; //移動中にしか歩くモーションが入らない
    bool isJumping; //ジャンプ中かどうか
    bool isMovingPrev;//移動状態の変化

    //プレイヤーの当たり判定
    float collisionOffsetX;
    float collisionOffsetY;
    float collisionWidth;
    float collisionHeight;

    sf::FloatRect getBounds() override{
        return sf::FloatRect(
            {X + collisionOffsetX, Y + collisionOffsetY},
            {collisionWidth, collisionHeight}
        );
    }
};

#endif