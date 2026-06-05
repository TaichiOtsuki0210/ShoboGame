#include <iostream>
#include "Player.h"
#include "Trap.h"
#include "Ground.h"
#include "Goal.h"
#include "StageLoader.h"
#include "DatabaseManager.h"
#include "SaveManager.h"
#include <memory>
#include <SFML/Graphics.hpp>
#include <windows.h>

using namespace std;

enum class Scene
{
    Title,
    PasswordInput,
    Register,
    Playing,
    AccountSelect,
    Clear,
    StageSelect,
};

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    sf::RenderWindow window(sf::VideoMode({1600u, 800u}), "ShoboGame");
    // フレームレート
    window.setFramerateLimit(60);

    Scene currentScene = Scene::Title;
    bool selectingLogin = true;
    bool gameClear = false;
    vector<AccountInfo> accountList;
    int selectedAccount = 0;
    int deathCount = 0;
    int selectedStage = 1;
    int clearedStage = 0; // クリア済みステージ数

    sf::Font font("assets/fonts/msgothic.ttc");

    // DB接続
    DatabaseManager db;
    db.connect("localhost", "root", "Taichi1775", "shobogame");
    SaveManager saveManager(&db);

    // タイトル画面テキスト
    sf::Text titleGameText(font, "ShoboGame", 60);
    titleGameText.setPosition({620.f, 200.f});
    sf::Text loginButton(font, "[ LOGIN ]", 40);
    loginButton.setPosition({700.f, 400.f});
    sf::Text registerButton(font, "[ REGISTER ]", 40);
    registerButton.setPosition({660.f, 480.f});

    // ログイン・登録画面テキスト
    string username = "";
    string password = "";
    bool inputtingUsername = true;

    sf::Text screenTitleText(font, "Login", 40);
    screenTitleText.setPosition({720.f, 200.f});
    sf::Text usernameLabel(font, "Username:", 30);
    usernameLabel.setPosition({500.f, 320.f});
    sf::Text usernameText(font, "", 30);
    usernameText.setPosition({700.f, 320.f});
    sf::Text passwordLabel(font, "Password:", 30);
    passwordLabel.setPosition({500.f, 380.f});
    sf::Text passwordText(font, "", 30);
    passwordText.setPosition({700.f, 380.f});
    sf::Text messageText(font, "Tab: switch / Enter: confirm", 24);
    messageText.setPosition({550.f, 450.f});
    messageText.setFillColor(sf::Color::Green);

    // ゲームオブジェクト
    auto objects = StageLoader::load("assets/stages/stage1.csv");
    Player *player = nullptr;
    for (auto &obj : objects)
    {
        player = dynamic_cast<Player *>(obj.get());
        if (player)
            break;
    }

    sf::View view(sf::FloatRect({0.f, 0.f}, {1600.f, 800.f}));

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto *keyEvent = event->getIf<sf::Event::KeyPressed>())
            {
                // タイトル画面
                if (currentScene == Scene::Title)
                {
                    if (keyEvent->code == sf::Keyboard::Key::Tab)
                        selectingLogin = !selectingLogin;
                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        username = "";
                        password = "";
                        inputtingUsername = true;
                        if (selectingLogin)
                        {
                            screenTitleText.setString("Login");
                            // currentScene = Scene::PasswordInput;
                            accountList = saveManager.getAccountList(); // DBアカウントリストの一覧を取得
                            selectedAccount = 0;
                            currentScene = Scene::AccountSelect;
                        }
                        else
                        {
                            screenTitleText.setString("Register");
                            currentScene = Scene::Register;
                        }
                    }
                }

                // ログイン画面
                else if (currentScene == Scene::PasswordInput)
                {
                    if (keyEvent->code == sf::Keyboard::Key::Tab)
                        inputtingUsername = !inputtingUsername;
                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        if (saveManager.login(username, password))
                        {
                            int stageId;
                            float savedX, savedY, savedTime;
                            if (saveManager.loadProgress(stageId, savedX, savedY, deathCount, savedTime))
                            {
                                player->X = savedX;
                                player->Y = savedY;
                            }
                            currentScene = Scene::Playing;
                        }
                    }
                    if (keyEvent->code == sf::Keyboard::Key::Backspace)
                    {
                        if (inputtingUsername && !username.empty())
                            username.pop_back();
                        else if (!inputtingUsername && !password.empty())
                            password.pop_back();
                    }
                }

                else if (currentScene == Scene::AccountSelect)
                {
                    if (keyEvent->code == sf::Keyboard::Key::Up)
                        selectedAccount = max(0, selectedAccount - 1);
                    if (keyEvent->code == sf::Keyboard::Key::Down)
                        selectedAccount = min((int)accountList.size() - 1, selectedAccount + 1);
                    if (keyEvent->code == sf::Keyboard::Key::Delete)
                        saveManager.deleteAccount(accountList[selectedAccount].id);
                    accountList = saveManager.getAccountList();
                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        username = accountList[selectedAccount].username;
                        password = "";
                        inputtingUsername = false; // パスワード入力から始める
                        currentScene = Scene::PasswordInput;
                    }
                }

                // ゴール画面
                else if (currentScene == Scene::Clear)
                {
                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        gameClear = false;
                        currentScene = Scene::StageSelect;
                    }
                }

                // 登録画面
                else if (currentScene == Scene::Register)
                {
                    if (keyEvent->code == sf::Keyboard::Key::Tab)
                        inputtingUsername = !inputtingUsername;
                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        saveManager.registerAccount(username, password);
                        saveManager.login(username, password);
                        currentScene = Scene::Playing;
                    }
                    if (keyEvent->code == sf::Keyboard::Key::Backspace)
                    {
                        if (inputtingUsername && !username.empty())
                            username.pop_back();
                        else if (!inputtingUsername && !password.empty())
                            password.pop_back();
                    }
                }
            }

            if (const auto *textEvent = event->getIf<sf::Event::TextEntered>())
            {
                if (currentScene == Scene::PasswordInput || currentScene == Scene::Register)
                {
                    if (textEvent->unicode >= 32 && textEvent->unicode < 128)
                    {
                        if (inputtingUsername)
                            username += static_cast<char>(textEvent->unicode);
                        else
                            password += static_cast<char>(textEvent->unicode);
                    }
                }
            }
        }

        // タイトル画面の描画
        if (currentScene == Scene::Title)
        {
            titleGameText.setFillColor(sf::Color::White);
            loginButton.setFillColor(selectingLogin ? sf::Color::Cyan : sf::Color::Yellow);
            registerButton.setFillColor(!selectingLogin ? sf::Color::Cyan : sf::Color::Yellow);

            window.clear(sf::Color::Black);
            window.draw(titleGameText);
            window.draw(loginButton);
            window.draw(registerButton);
            window.display();
        }
        else if (currentScene == Scene::AccountSelect)
        {
            window.clear(sf::Color::Black);

            sf::Text selectTitle(font, "Select Account", 40);
            selectTitle.setPosition({600.f, 100.f});
            window.draw(selectTitle);

            // アカウント一覧を表示
            for (int i = 0; i < (int)accountList.size(); i++)
            {
                string info = accountList[i].username +
                              "  Stage:" + to_string(accountList[i].stageId) +
                              "  Death:" + to_string(accountList[i].deathCount);
                sf::Text accountText(font, info, 30);
                accountText.setPosition({400.f, 250.f + i * 80.f});

                // 選択中は色を変える
                if (i == selectedAccount)
                    accountText.setFillColor(sf::Color::Cyan);
                else
                    accountText.setFillColor(sf::Color::White);

                window.draw(accountText);
            }

            window.display();
        }

        // ログイン・登録画面の描画
        else if (currentScene == Scene::PasswordInput || currentScene == Scene::Register)
        {
            usernameText.setString(username);
            passwordText.setString(string(password.size(), '*'));
            usernameText.setFillColor(inputtingUsername ? sf::Color::Cyan : sf::Color::Yellow);
            passwordText.setFillColor(!inputtingUsername ? sf::Color::Cyan : sf::Color::Yellow);

            window.clear(sf::Color::Black);
            window.draw(screenTitleText);
            window.draw(usernameLabel);
            window.draw(usernameText);
            window.draw(passwordLabel);
            window.draw(passwordText);
            window.draw(messageText);
            window.display();
        }

        else if (currentScene == Scene::Clear)
        {
            // 画面をデフォルトの位置に戻す
            window.setView(window.getDefaultView());
            window.clear(sf::Color::Black);

            // デフォルトの位置にクリア画面を出す
            sf::Text clearText(font, "STAGE CLEAR!", 60);
            clearText.setPosition({550.f, 300.f});
            clearText.setFillColor(sf::Color::Yellow);

            sf::Text nextText(font, "Press Enter to continue", 30);
            nextText.setPosition({580.f, 420.f});
            nextText.setFillColor(sf::Color::White);

            window.draw(clearText);
            window.draw(nextText);
            window.display();
        }

        // ゲームプレイ
        else if (currentScene == Scene::Playing)
        {
            for (auto &obj : objects)
            {
                Trap *trap = dynamic_cast<Trap *>(obj.get());
                if (trap && player->getBounds().findIntersection(trap->getBounds()))
                {
                    player->X = 100.f;
                    player->Y = 600.f;
                    player->velocityY = 0.f;
                    deathCount++;
                    saveManager.saveProgress(1, player->X, player->Y, deathCount, 0.f);
                }
            }

            for (auto &obj : objects)
            {
                Ground *ground = dynamic_cast<Ground *>(obj.get());
                if (ground && player->getBounds().findIntersection(ground->getBounds()))
                {
                    player->Y = ground->Y - player->height;
                    player->velocityY = 0.f;
                    player->isGrounded = true;
                }
            }

            if (player->Y > 900.f)
            {
                player->X = 100.f;
                player->Y = 600.f;
                player->velocityY = 0.f;
                player->isGrounded = false;
                deathCount++;
                saveManager.saveProgress(1, player->X, player->Y, deathCount, 0.f);
            }

            for (auto &obj : objects)
            {
                Goal *goal = dynamic_cast<Goal *>(obj.get());
                if (goal && player->getBounds().findIntersection(goal->getBounds()))
                {
                    saveManager.saveClearedStage(1);
                    gameClear = true;
                    currentScene = Scene::Clear;
                }
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
                player->right();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
                player->left();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
                player->jump();

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                saveManager.saveProgress(1, player->X, player->Y, deathCount, 0.f);

            for (auto &obj : objects)
                obj->update();

            window.clear(sf::Color::Black);
            view.setCenter({player->X + player->width / 2.f, 400.f});
            window.setView(view);
            for (auto &obj : objects)
                obj->draw(window);
            window.display();
        }
    }

    return 0;
}