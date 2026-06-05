#ifndef STAGELOADER_H
#define STAGELOADER_H
#include "Character.h"
#include <vector>
#include <memory>
#include <string>

class StageLoader
{
public:
    static std::vector<std::unique_ptr<Character>> load(const std::string &filepath);
};

#endif