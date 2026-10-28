#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H
#include "DatabaseManager.h"
#include <string>
#include <vector>

struct AccountInfo
{
    int id;
    std::string username;
    int stageId;
    int deathCount;
};

class SaveManager
{
public:
    SaveManager(DatabaseManager *db);

    bool registerAccount(const std::string &username, const std::string &password);
    bool login(const std::string &username, const std::string &password);
    bool saveProgress(int stageId, float playerX, float playerY, int deathCount, float elapsedTime);
    bool loadProgress(int &stageId, float &playerX, float &playerY, int &deathCount, float &elapsedTime);
    bool deleteAccount(int targetAccountId);
    std::vector<AccountInfo> getAccountList();
    bool saveClearedStage(int stageId);
    bool deleteProgress(int targetAccountId = 0);
    int getClearedStage();

    int getAccountId() { return accountId; }
    bool isLoggedIn() { return accountId > 0; }

private:
    DatabaseManager *db;
    int accountId;
};


#endif