#ifndef CHARACTER_H
#define CHARACTER_H
#include <SFML/Graphics.hpp>

class Character
{
public:
    float X, Y;
    float width, height;

    virtual void update();                       // 毎フレームの更新処理
    virtual void draw(sf::RenderWindow &window); // 描画処理
    virtual ~Character();                        // 仮想デストラクタ
    virtual sf::FloatRect getBounds();                   // 当たり判定用の矩形を返す
};

#endif