#include <iostream>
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
}

void Player::left()
{
    X -= 5.f;
}

// コンストラクタ
Player::Player() : Character()
{
    X = 100.f;
    Y = 400.f;
    width = 50.f;
    height = 50.f;
    velocityY = 0.f;
    isGrounded = true;
}

// オーバーライド
void Player::update()
{
    velocityY += 0.5f;
    Y += velocityY;

}

void Player::draw(sf::RenderWindow &window)
{

    sf::RectangleShape rect(sf::Vector2f(width, height));

    rect.setPosition(sf::Vector2f(X, Y));

    rect.setFillColor(sf::Color::Blue);

    window.draw(rect);
}