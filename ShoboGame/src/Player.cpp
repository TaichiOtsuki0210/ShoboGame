#include <iostream>
#include "Character.h"
#include "Player.h"

using namespace std;

void Player::jump()
{
    if (isGrounded == true)
    {
        velocityY = -20.f;
        isGrounded = false;
    }
}

void Player::right()
{
    X += 5.f;
    facingRight = true;
    isMoving = true;
}

void Player::left()
{
    X -= 5.f;
    facingRight = false;
    isMoving = true;
}

// コンストラクタ
Player::Player() : Character()
{

    X = 100.f;
    Y = 600.f;
    velocityY = 0.f;
    isGrounded = false;

    // アニメーション設定
    animFrame = 0;
    animTimer = 0.f;
    animSpeed = 0.15f; // フレーム切り替え速度
    facingRight = true;
    frameWidth = 0;
    frameHeight = 0;

    // 画像読み込み
    if (texture.loadFromFile("assets/images/player_skeleton.png"))
    {
        frameWidth = texture.getSize().x / 4; // 4フレーム分割
        frameHeight = texture.getSize().y;

        // 画像を読み込み後に縦横比率を計算する
        float aspectRatio = (float)frameWidth / (float)frameHeight;
        height = 180.f;
        width = height * aspectRatio;

        sprite.emplace(texture);
        sprite->setTextureRect(sf::IntRect(
            {0, 0}, {frameWidth, frameHeight}));
    }

    // 止まりテクスチャ
    idleTexture.loadFromFile("assets/images/idle_skeleton.png");

    // ジャンプテクスチャ
    jumpTexture.loadFromFile("assets/images/jump_skeleton.png");

    isJumping = false;

    collisionOffsetX = 10.f;
    collisionOffsetY = 0.f;
    collisionWidth = 70.f;
    collisionHeight = 160.f;
}

// オーバーライド
void Player::update()
{
    velocityY += 0.5f;
    Y += velocityY;

    // アニメーション更新
    if (isMoving)
    {
        animTimer += 0.016f; // 1フレーム分の時間
        if (animTimer >= animSpeed)
        {
            animTimer = 0.f;
            animFrame = (animFrame + 1) % 4; // 0→1→2→3→0と繰り返す
        }
    }
    else
    {
        animFrame = 0;
    }

    isMovingPrev = isMoving;
    isMoving = false;

    if (!isGrounded)
        isJumping = true;
    else
        isJumping = false;
}

void Player::draw(sf::RenderWindow &window)
{
    if (frameWidth > 0)
    {
        float texWidth;
        float texHeight;

        if (isJumping)
        {
            sprite->setTexture(jumpTexture);
            texWidth = jumpTexture.getSize().x;
            texHeight = jumpTexture.getSize().y;
            sprite->setTextureRect(sf::IntRect({0, 0}, {(int)texWidth, (int)texHeight}));
        }
        else if (!isMovingPrev)
        {
            sprite->setTexture(idleTexture);
            texWidth = idleTexture.getSize().x;
            texHeight = idleTexture.getSize().y;
            sprite->setTextureRect(sf::IntRect({0, 0}, {(int)texWidth, (int)texHeight}));
        }
        else
        {
            sprite->setTexture(texture);
            texWidth = frameWidth; // 1フレーム分の幅
            texHeight = frameHeight;
            sprite->setTextureRect(sf::IntRect(
                {animFrame * frameWidth, 0},
                {frameWidth, frameHeight}));
        }

        float scaleX, scaleY;

        if (isJumping || !isMovingPrev)
        {
            // idle・jumpは正方形なのでheightを基準に正方形で表示
            scaleX = height / texWidth;
            scaleY = height / texHeight;
        }
        else
        {
            // 歩きはframeWidthを基準
            scaleX = width / texWidth;
            scaleY = height / texHeight;
        }
        if (facingRight)
        {
            sprite->setScale({scaleX, scaleY});
            sprite->setPosition({X, Y});
        }
        else
        {
            sprite->setScale({-scaleX, scaleY});
            sprite->setPosition({X + width, Y});
        }
        window.draw(*sprite);
    }
    else
    {
        sf::CircleShape circle(width / 2.f);
        circle.setPosition({X, Y});
        circle.setFillColor(sf::Color::Blue);
        window.draw(circle);
    }
}
