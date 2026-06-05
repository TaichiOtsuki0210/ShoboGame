#include "DatabaseManager.h"
#include <iostream>

using namespace std;

DatabaseManager::DatabaseManager() {
    conn = mysql_init(nullptr);
}

DatabaseManager::~DatabaseManager() {
    disconnect();
}

bool DatabaseManager::connect(const string& host, const string& user,
                               const string& password, const string& database) {
    if (!mysql_real_connect(conn, host.c_str(), user.c_str(), 
                            password.c_str(), database.c_str(), 3306, nullptr, 0)) {
        cout << "接続失敗: " << mysql_error(conn) << endl;
        return false;
    }
    cout << "MySQL接続成功！" << endl;
    return true;
}

void DatabaseManager::disconnect() {
    if (conn) {
        mysql_close(conn);
        conn = nullptr;
    }
}

bool DatabaseManager::execute(const string& sql) {
    if (mysql_query(conn, sql.c_str())) {
        cout << "SQL実行失敗: " << mysql_error(conn) << endl;
        return false;
    }
    return true;
}

MYSQL* DatabaseManager::getConnection() {
    return conn;
}