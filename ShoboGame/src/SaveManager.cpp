#include "SaveManager.h"
#include <iostream>
#include <string>

using namespace std;

SaveManager::SaveManager(DatabaseManager *db)
{
    this->db = db;
    accountId = 0;
}

bool SaveManager::registerAccount(const string &username, const string &password)
{
    string sql = "INSERT INTO accounts (username, password) VALUES ('" + username + "', '" + password + "')";
    if (!db->execute(sql))
    {
        cout << "アカウント登録失敗" << endl;
        return false;
    }
    cout << "アカウント登録成功！" << endl;
    return true;
}

bool SaveManager::login(const string &username, const string &password)
{
    string sql = "SELECT id FROM accounts WHERE username='" + username + "' AND password='" + password + "'";

    if (mysql_query(db->getConnection(), sql.c_str()))
    {
        return false;
    }

    MYSQL_RES *result = mysql_store_result(db->getConnection());
    MYSQL_ROW row = mysql_fetch_row(result);

    if (row)
    {
        accountId = stoi(row[0]);
        cout << "ログイン成功！ AccountID: " << accountId << endl;
        mysql_free_result(result);
        return true;
    }

    mysql_free_result(result);
    cout << "ログイン失敗" << endl;
    return false;
}

bool SaveManager::saveProgress(int stageId, float playerX, float playerY,
                               int deathCount, float elapsedTime)
{
    string sql = "INSERT INTO progress (account_id, stage_id, player_x, player_y, death_count, elapsed_time) "
                 "VALUES (" +
                 to_string(accountId) + ", " + to_string(stageId) + ", " + to_string(playerX) + ", " + to_string(playerY) + ", " + to_string(deathCount) + ", " + to_string(elapsedTime) + ") "
                                                                                                                                                                                           "ON DUPLICATE KEY UPDATE stage_id=" +
                 to_string(stageId) + ", "
                                      "player_x=" +
                 to_string(playerX) + ", player_y=" + to_string(playerY) + ", "
                                                                           "death_count=" +
                 to_string(deathCount) + ", elapsed_time=" + to_string(elapsedTime);
    return db->execute(sql);
}

bool SaveManager::loadProgress(int &stageId, float &playerX, float &playerY,
                               int &deathCount, float &elapsedTime)
{
    string sql = "SELECT stage_id, player_x, player_y, death_count, elapsed_time "
                 "FROM progress WHERE account_id=" +
                 to_string(accountId) +
                 " ORDER BY saved_at DESC LIMIT 1";

    if (mysql_query(db->getConnection(), sql.c_str()))
    {
        return false;
    }

    MYSQL_RES *result = mysql_store_result(db->getConnection());
    MYSQL_ROW row = mysql_fetch_row(result);

    if (row)
    {
        stageId = stoi(row[0]);
        playerX = stof(row[1]);
        playerY = stof(row[2]);
        deathCount = stoi(row[3]);
        elapsedTime = stof(row[4]);
        mysql_free_result(result);
        return true;
    }

    mysql_free_result(result);
    return false;
}

bool SaveManager::deleteAccount(int targetAccountId)
{
    int id = (targetAccountId > 0) ? targetAccountId : accountId;
    string sql1 = "DELETE FROM progress WHERE account_id = " + to_string(id);
    string sql2 = "DELETE FROM accounts WHERE id = " + to_string(id);

    db->execute(sql1);
    return db->execute(sql2);
}

//クリアしていないステージを最新として残す
bool SaveManager::saveClearedStage(int stageId)
{
    //現在のクリアステージのロード
    int current = getClearedStage();

    //今のクリアステージより大きい場合のみ更新
    if(stageId > current){
    string sql = "UPDATE progress SET cleared_stage = " + to_string(stageId) +
                 " WHERE account_id = " + to_string(accountId);
    return db->execute(sql);
    }
    return true;
}

int SaveManager::getClearedStage()
{
    string sql = "SELECT cleared_stage FROM progress WHERE account_id = " + to_string(accountId);

    if (mysql_query(db->getConnection(), sql.c_str()))
    {
        return 0;
    }

    MYSQL_RES *result = mysql_store_result(db->getConnection());
    MYSQL_ROW row = mysql_fetch_row(result);

    int cleared = 0;
    if (row && row[0])
    {
        cleared = stoi(row[0]);
    }

    mysql_free_result(result);
    return cleared;
}
// アカウントの状態を返す
vector<AccountInfo> SaveManager::getAccountList()
{
    vector<AccountInfo> list;

    string sql = "SELECT a.id, a.username, "
                 "MAX(p.stage_id) as stage_id, "
                 "MAX(p.death_count) as death_count "
                 "FROM accounts a "
                 "LEFT JOIN progress p ON a.id = p.account_id "
                 "GROUP BY a.id, a.username "
                 "ORDER BY MAX(p.saved_at) DESC";

    if (mysql_query(db->getConnection(), sql.c_str()))
    {
        return list;
    }

    MYSQL_RES *result = mysql_store_result(db->getConnection());
    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)))
    {
        AccountInfo info;
        info.id = stoi(row[0]);
        info.username = row[1];
        info.stageId = row[2] ? stoi(row[2]) : 1;
        info.deathCount = row[3] ? stoi(row[3]) : 0;
        list.push_back(info);
    }

    mysql_free_result(result);
    return list;
}