#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Player.h"
#include "Trap.h"
#include "Ground.h"
#include "Goal.h"
#include "StageLoader.h"

using namespace std;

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
        string type, Xstr, Ystr, Wstr, Hstr;

        getline(ss, type, ',');
        getline(ss, Xstr, ',');
        getline(ss, Ystr, ',');
        getline(ss, Wstr, ',');
        getline(ss, Hstr, ',');

        float x = stof(Xstr);
        float y = stof(Ystr);
        float width = stof(Wstr);
        float height = stof(Hstr);

        if (type == "player")
        {
            auto obj = make_unique<Player>();
            obj->X = x;
            obj->Y = y;
            obj->width = width;
            obj->height = height;
            objects.push_back(move(obj));
        }
        else if (type == "trap")
        {
            auto obj = make_unique<Trap>();
            obj->X = x;
            obj->Y = y;
            obj->width = width;
            obj->height = height;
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
