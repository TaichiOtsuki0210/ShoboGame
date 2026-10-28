#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Player.h"
#include "Trap.h"
#include "Ground.h"
#include "FallGround.h"
#include "NomalEnemy.h"
#include "SpikeTrap.h"
#include "Goal.h"
#include "StageLoader.h"


using namespace std;

//csvの情報を変更することによってオブジェクトの配置を決めれるコード
vector<unique_ptr<Character>> StageLoader::load(const string &filepath)
{
    vector<std::unique_ptr<Character>> objects;
    ifstream file(filepath);

    if (!file.is_open())
    {
        return objects;
    }

    string line;

    getline(file, line);

    while (getline(file, line))
    {
        stringstream ss(line);
        string type, Xstr, Ystr, Wstr, Hstr, colorStr;

        getline(ss, type, ',');
        getline(ss, Xstr, ',');
        getline(ss, Ystr, ',');
        getline(ss, Wstr, ',');
        getline(ss, Hstr, ',');
        getline(ss, colorStr, ',');

        float x = stof(Xstr);
        float y = stof(Ystr);
        float width = stof(Wstr);
        float height = stof(Hstr);

        if (type == "player")
        {
            auto obj = make_unique<Player>();
            obj->X = x;
            obj->Y = y;
            objects.push_back(move(obj));
        }
        else if (type == "trap")
        {
            auto obj = make_unique<Trap>();
            obj->X = x;
            obj->Y = y;
            obj->width = width;
            obj->height = height;
            if (colorStr == "red")
                obj->trapColor = sf::Color::Red;
            else if (colorStr == "blue")
                obj->trapColor = sf::Color::Blue;
            else if (colorStr == "yellow")
                obj->trapColor = sf::Color::Yellow;
            else if (colorStr == "green")
                obj->trapColor = sf::Color::Green;
            else
                obj->trapColor = sf::Color::Red;
            obj->loadTexture(obj->trapColor);
            objects.push_back(move(obj));
        }
        else if (type == "ground")
        {
            auto obj = make_unique<Ground>();
            obj->X = x;
            obj->Y = y;
            obj->width = width;
            obj->height = height;
            objects.push_back(move(obj));
        }
        else if (type == "fallground")
        {
            auto obj = make_unique<FallGround>();
            obj->X = x;
            obj->Y = y;
            obj->width = width;
            obj->height = height;
            objects.push_back(move(obj));
        }
        else if (type == "nomalenemy")
        {
            auto obj = make_unique<NomalEnemy>();
            obj->X = x;
            obj->Y = y;
            obj->width = width;
            obj->height = height;
            obj->startX = x;
            objects.push_back(move(obj));
        }
        else if (type == "spiketrap")
        {
            auto obj = make_unique<SpikeTrap>();
            obj->X = x;
            obj->Y = y;
            obj->width = width;
            obj->height = height;
            objects.push_back(move(obj));
        }
        else if (type == "goal")
        {
            auto obj = make_unique<Goal>();
            obj->X = x;
            obj->Y = y;
            obj->width = width;
            obj->height = height;
            objects.push_back(move(obj));
        }
    }

    return objects;
}
