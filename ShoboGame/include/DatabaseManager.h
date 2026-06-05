#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H
#include <mysql.h>
#include <string>

class DatabaseManager {
public:
    DatabaseManager();
    ~DatabaseManager();
    
    bool connect(const std::string& host, const std::string& user, 
                 const std::string& password, const std::string& database);
    void disconnect();
    bool execute(const std::string& sql);
    MYSQL* getConnection();

private:
    MYSQL* conn;  // MySQL接続ポインタ
};

#endif