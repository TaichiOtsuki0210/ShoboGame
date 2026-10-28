#include <iostream>
#include <cmath>
#include "Player.h"
#include "Trap.h"
#include "Ground.h"
#include "Goal.h"
#include "StageLoader.h"
#include "DatabaseManager.h"
#include "FallGround.h"
#include "NomalEnemy.h"
#include "SpikeTrap.h"
#include "SaveManager.h"
#include "Particle.h"
#include "ParticleManager.h"
#include <memory>
#include <SFML/Graphics.hpp>
#include <windows.h>
#include <SFML/Audio.hpp>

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
    window.setFramerateLimit(60);

    Scene currentScene = Scene::Title;
    int menuIndex = 0;
    bool gameClear = false;
    vector<AccountInfo> accountList;
    int selectedAccount = 0;
    int deathCount = 0;
    int selectedStage = 1; // ステージ選択
    int clearedStage = 0;
    int inputIndex = 0;
    bool died = false; // デス判定が重複しないようにする
    bool isDead = false;
    sf::Clock deathClock;

    sf::Font font("assets/fonts/ALGER.TTF");

    DatabaseManager db; // データベース接続
    db.connect("localhost", "root", "Taichi1775", "shobogame");
    SaveManager saveManager(&db);

    // タイトル画面テキスト
    sf::Text titleGameText(font, "ShoboGame", 60);
    titleGameText.setPosition({550.f, 150.f});
    titleGameText.setFillColor(sf::Color(220, 50, 50));
    sf::Text loginButton(font, " LOGIN ", 40);
    loginButton.setPosition({680.f, 400.f});
    loginButton.setFillColor(menuIndex == 0 ? sf::Color(255, 200, 50) : sf::Color(150, 150, 150));
    sf::Text registerButton(font, " NEWGAME ", 40);
    registerButton.setPosition({650.f, 480.f});
    registerButton.setFillColor(menuIndex == 1 ? sf::Color(255, 200, 50) : sf::Color(150, 150, 150));

    sf::Texture titleBgTexture;
    sf::Sprite titleBgSprite(titleBgTexture);
    if (titleBgTexture.loadFromFile("assets/images/title_bg.png"))
    {
        titleBgSprite = sf::Sprite(titleBgTexture);
    }

    // ログイン・登録画面テキスト
    string username = "";
    string password = "";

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
    sf::Text messageText(font, "Enter: next   Backspace: back   Esc: title", 24);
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

    sf::View view(sf::FloatRect({0.f, 0.f}, {2400.f, 1200.f}));
    ParticleManager particleManager;

    // 効果音
    sf::SoundBuffer jumpBuffer, deathBuffer, clearBuffer;
    jumpBuffer.loadFromFile("assets/sounds/jump.wav");
    deathBuffer.loadFromFile("assets/sounds/death.wav");
    clearBuffer.loadFromFile("assets/sounds/clear.wav");

    sf::Sound jumpSound(jumpBuffer);
    sf::Sound deathSound(deathBuffer);
    sf::Sound clearSound(clearBuffer);

    auto die = [&]()
    {
        if (isDead)
            return;
        deathSound.play();
        particleManager.spawn(
            player->X + player->width / 2.f,
            player->Y + player->height / 2.f);
        deathCount++;
        saveManager.saveProgress(selectedStage, player->X, player->Y, deathCount, 0.f);
        isDead = true;
        deathClock.restart();
    };
    // 死亡処理をまとめるラムダ関数
    auto respawn = [&]()
    {
        isDead = false;
        objects = StageLoader::load("assets/stages/stage" + to_string(selectedStage) + ".csv");
        player = nullptr;
        for (auto &obj : objects)
        {
            player = dynamic_cast<Player *>(obj.get());
            if (player)
                break;
        }
    };

    // BG設定
    sf::Texture bgTexture;
    sf::Sprite bgSprite(bgTexture);
    if (bgTexture.loadFromFile("assets/images/play_bg.png"))
    {
        bgSprite = sf::Sprite(bgTexture);
    }

    sf::Texture btnNormalTex, btnSelectedTex;
    if (!btnNormalTex.loadFromFile("assets/images/button_normal.png"))
        cout << "button_normal.png load failed" << endl;
    if (!btnSelectedTex.loadFromFile("assets/images/button_selected.png"))
        cout << "button_selected.png load failed" << endl;

    sf::Sprite loginBtnSprite(btnNormalTex);
    sf::Sprite registerBtnSprite(btnNormalTex);

    sf::Texture menuBgTexture, panelTexture;
    if (!menuBgTexture.loadFromFile("assets/images/menu_bg.png"))
        cout << "menu_bg.png load failed" << endl;
    if (!panelTexture.loadFromFile("assets/images/panel.png"))
        cout << "panel.png load failed" << endl;

    sf::Sprite menuBgSprite(menuBgTexture);
    sf::Sprite panelSprite(panelTexture);

    // 背景：画面全体に合わせる
    auto drawMenuBg = [&]()
    {
        window.setView(window.getDefaultView());
        menuBgSprite.setPosition({0.f, 0.f});
        menuBgSprite.setScale({1600.f / menuBgTexture.getSize().x,
                               800.f / menuBgTexture.getSize().y});
        window.draw(menuBgSprite);
    };

    // パネル：左上(x,y)、幅w、高さhを指定して描画
    auto drawPanel = [&](float x, float y, float w, float h)
    {
        panelSprite.setPosition({x, y});
        panelSprite.setScale({w / panelTexture.getSize().x,
                              h / panelTexture.getSize().y});
        window.draw(panelSprite);
    };

    // BGM
    sf::Music bgm;
    bgm.openFromFile("assets/sounds/bgm.wav");
    bgm.setLooping(true); // ループ再生
    bgm.setVolume(10.f);

    const int kVisibleRows = 4; // 一度に見せる行数
    int accountScroll = 0;      // アカウント一覧の先頭位置
    int stageScroll = 0;        // ステージ一覧の先頭位置

    // 選択中の行が画面内に入るように、先頭位置を調整する
    auto adjustScroll = [&](int selected, int total, int &scroll)
    {
        if (selected < scroll)
            scroll = selected;
        if (selected >= scroll + kVisibleRows)
            scroll = selected - kVisibleRows + 1;
        scroll = max(0, min(scroll, max(0, total - kVisibleRows)));
    };

    // 操作方法の表示
    sf::Text controlsText(font,
                          "A/D : Move\n"
                          "Space      : Jump\n"
                          "Esc        : Stage Select",
                          22);
    controlsText.setPosition({30.f, 28.f});
    controlsText.setFillColor(sf::Color::White);

    sf::RectangleShape controlsBox(sf::Vector2f(330.f, 140.f));
    controlsBox.setPosition({15.f, 15.f});
    controlsBox.setFillColor(sf::Color(0, 0, 0, 150)); // 半透明の黒
    controlsBox.setOutlineColor(sf::Color(255, 200, 50));
    controlsBox.setOutlineThickness(2.f);

    sf::Text deathText(font, "", 24);
    deathText.setPosition({30.f, 170.f});
    deathText.setFillColor(sf::Color(220, 50, 50));

    // ゲームループ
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
                    if (keyEvent->code == sf::Keyboard::Key::W)
                        menuIndex = max(0, menuIndex - 1);
                    if (keyEvent->code == sf::Keyboard::Key::S)
                        menuIndex = min(1, menuIndex + 1);

                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        username = "";
                        password = "";
                        inputIndex = 0;
                        if (menuIndex == 0)
                        {
                            screenTitleText.setString("Login");
                            accountList = saveManager.getAccountList();
                            selectedAccount = 0;
                            currentScene = Scene::AccountSelect;
                        }
                        else
                        {
                            screenTitleText.setString("Register");
                            messageText.setString("Enter: next   Backspace: back   Esc: title");
                            currentScene = Scene::Register;
                        }
                    }
                }

                // ログイン画面
                else if (currentScene == Scene::PasswordInput)
                {
                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        if (saveManager.login(username, password))
                        {
                            deathCount = 0;
                            int stageId;
                            float savedX, savedY, savedTime;
                            saveManager.loadProgress(stageId, savedX, savedY, deathCount, savedTime);

                            clearedStage = saveManager.getClearedStage();
                            if (clearedStage > 0)
                                currentScene = Scene::StageSelect;
                            else
                            {
                                currentScene = Scene::Playing;
                                if (bgm.getStatus() != sf::Music::Status::Playing)
                                    bgm.play();
                            }
                        }
                    }
                    if (keyEvent->code == sf::Keyboard::Key::Backspace)
                    {
                        if (!password.empty())
                            password.pop_back();
                    }
                    if (keyEvent->code == sf::Keyboard::Key::Escape)
                        currentScene = Scene::AccountSelect;
                }

                // アカウント選択
                else if (currentScene == Scene::AccountSelect)
                {
                    if (keyEvent->code == sf::Keyboard::Key::W)
                        selectedAccount = max(0, selectedAccount - 1);

                    if (keyEvent->code == sf::Keyboard::Key::S)
                        selectedAccount = max(0, min((int)accountList.size() - 1, selectedAccount + 1));

                    if (keyEvent->code == sf::Keyboard::Key::Delete)
                    {
                        if (!accountList.empty())
                        {
                            saveManager.deleteAccount(accountList[selectedAccount].id);
                            accountList = saveManager.getAccountList();

                            if (selectedAccount >= (int)accountList.size())
                                selectedAccount = max(0, (int)accountList.size() - 1);
                        }
                    }

                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        if (!accountList.empty())
                        {
                            username = accountList[selectedAccount].username;
                            password = "";
                            inputIndex = 1;
                            messageText.setString("Enter: login   Esc: back");
                            currentScene = Scene::PasswordInput;
                        }
                    }

                    if (keyEvent->code == sf::Keyboard::Key::Escape)
                    {
                        currentScene = Scene::Title;
                    }
                }

                // ステージ選択
                else if (currentScene == Scene::StageSelect)
                {
                    if (keyEvent->code == sf::Keyboard::Key::W ||
                        keyEvent->code == sf::Keyboard::Key::A)
                        selectedStage = max(1, selectedStage - 1);

                    if (keyEvent->code == sf::Keyboard::Key::S ||
                        keyEvent->code == sf::Keyboard::Key::D)
                        selectedStage = min(clearedStage + 1, selectedStage + 1);
                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        string csvPath = "assets/stages/stage" + to_string(selectedStage) + ".csv";
                        objects = StageLoader::load(csvPath);
                        player = nullptr;
                        for (auto &obj : objects)
                        {
                            player = dynamic_cast<Player *>(obj.get());
                            if (player)
                                break;
                        }
                        gameClear = false;
                        isDead = false;
                        currentScene = Scene::Playing;
                        if (bgm.getStatus() != sf::Music::Status::Playing)
                            bgm.play();
                    }

                    if (keyEvent->code == sf::Keyboard::Key::Escape)
                    {
                        currentScene = Scene::AccountSelect;
                    }
                }

                else if (currentScene == Scene::Playing)
                {
                    if (keyEvent->code == sf::Keyboard::Key::Space)
                    {
                        if (player->isGrounded)
                        {
                            player->jump();
                            jumpSound.play();
                        }
                    }
                }

                // クリア画面
                else if (currentScene == Scene::Clear)
                {
                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        gameClear = false;
                        clearedStage = saveManager.getClearedStage();
                        currentScene = Scene::StageSelect;
                    }
                }

                // 登録画面
                else if (currentScene == Scene::Register)
                {
                    if (keyEvent->code == sf::Keyboard::Key::Enter)
                    {
                        if (inputIndex == 0)
                        {
                            // ユーザー名を確定してパスワード欄へ
                            if (!username.empty())
                                inputIndex = 1;
                        }
                        else
                        {
                            // パスワードを確定して登録、ゲーム開始
                            if (!password.empty())
                            {
                                if (saveManager.registerAccount(username, password))
                                {
                                    if (saveManager.login(username, password))
                                    {
                                        deathCount = 0;
                                        currentScene = Scene::Playing;
                                    }
                                }
                                else
                                {
                                    // 重複などで失敗したらユーザー名の入力に戻す
                                    messageText.setString("Username already exists");
                                    inputIndex = 0;
                                }
                            }
                        }
                    }

                    if (keyEvent->code == sf::Keyboard::Key::Backspace)
                    {
                        if (inputIndex == 0)
                        {
                            if (!username.empty())
                                username.pop_back();
                        }
                        else
                        {
                            if (password.empty())
                                inputIndex = 0; // 空のBackspaceでユーザー名に戻る
                            else
                                password.pop_back();
                        }
                    }

                    if (keyEvent->code == sf::Keyboard::Key::Escape)
                        currentScene = Scene::Title;
                }
            }

            if (const auto *textEvent = event->getIf<sf::Event::TextEntered>())
            {
                if (currentScene == Scene::PasswordInput || currentScene == Scene::Register)
                {
                    if (textEvent->unicode >= 32 && textEvent->unicode < 128)
                    {
                        if (currentScene == Scene::PasswordInput)
                        {
                            // PasswordInput画面はパスワードのみ入力
                            password += static_cast<char>(textEvent->unicode);
                        }
                        else if (currentScene == Scene::Register)
                        {
                            if (inputIndex == 0)
                                username += static_cast<char>(textEvent->unicode);
                            else
                                password += static_cast<char>(textEvent->unicode);
                        }
                    }
                }
            }
        }

        // タイトル画面の描画
        if (currentScene == Scene::Title)
        {
            titleGameText.setFillColor(sf::Color(220, 50, 50));
            window.clear(sf::Color(15, 5, 25));
            window.draw(titleBgSprite);
            window.draw(titleGameText);

            // 画像の大きさを 300x60 に合わせる
            auto fitSprite = [&](sf::Sprite &s, const sf::Texture &t, float x, float y)
            {
                s.setTexture(t, true);
                s.setPosition({x, y});
                s.setScale({300.f / t.getSize().x, 60.f / t.getSize().y});
            };

            fitSprite(loginBtnSprite, menuIndex == 0 ? btnSelectedTex : btnNormalTex, 615.f, 395.f);
            fitSprite(registerBtnSprite, menuIndex == 1 ? btnSelectedTex : btnNormalTex, 615.f, 475.f);

            window.draw(loginBtnSprite);
            window.draw(loginButton); // 文字は画像の上に重ねる
            window.draw(registerBtnSprite);
            window.draw(registerButton);

            window.display();
        }

        // アカウント選択画面の描画
        else if (currentScene == Scene::AccountSelect)
        {
            window.clear(sf::Color(10, 10, 30));
            drawMenuBg();
            drawPanel(300.f, 80.f, 1000.f, 640.f);

            sf::Text selectTitle(font, "Select Account", 40);
            selectTitle.setPosition({600.f, 175.f});
            window.draw(selectTitle);

            adjustScroll(selectedAccount, (int)accountList.size(), accountScroll);
            int accountEnd = min((int)accountList.size(), accountScroll + kVisibleRows);

            for (int i = accountScroll; i < accountEnd; i++)
            {
                string info = accountList[i].username +
                              "  Stage:" + to_string(accountList[i].stageId) +
                              "  Death:" + to_string(accountList[i].deathCount);
                sf::Text accountText(font, info, 30);
                accountText.setPosition({400.f, 250.f + (i - accountScroll) * 80.f});
                accountText.setFillColor(i == selectedAccount ? sf::Color::Cyan : sf::Color::White);
                window.draw(accountText);
            }

            // まだ上や下に続きがあるときの目印
            if (accountScroll > 0)
            {
                sf::Text up(font, "^", 28);
                up.setPosition({780.f, 205.f});
                window.draw(up);
            }
            if (accountEnd < (int)accountList.size())
            {
                sf::Text down(font, "v", 28);
                down.setPosition({780.f, 545.f});
                window.draw(down);
            }

            sf::Text hint(font, "Up: W   Dwon: S   Enter: login   Delete: delete   Back: esc", 24);
            hint.setPosition({400.f, 590.f});
            hint.setFillColor(sf::Color::Green);
            window.draw(hint);
            window.display();
        }

        // ログイン・登録画面の描画
        else if (currentScene == Scene::PasswordInput || currentScene == Scene::Register)
        {
            usernameText.setString(username);
            passwordText.setString(string(password.size(), '*'));
            usernameText.setFillColor(inputIndex == 0 ? sf::Color::Cyan : sf::Color::Yellow);
            passwordText.setFillColor(inputIndex == 1 ? sf::Color::Cyan : sf::Color::Yellow);
            window.clear(sf::Color(10, 10, 30));
            drawMenuBg();
            drawPanel(400.f, 130.f, 800.f, 520.f);
            window.draw(screenTitleText);
            window.draw(usernameLabel);
            window.draw(usernameText);
            window.draw(passwordLabel);
            window.draw(passwordText);
            window.draw(messageText);
            window.display();
        }

        // クリア画面の描画
        else if (currentScene == Scene::Clear)
        {
            window.setView(window.getDefaultView());
            window.clear(sf::Color::Black);
            drawMenuBg();
            drawPanel(400.f, 200.f, 800.f, 400.f);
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

        // ステージ選択画面の描画
        else if (currentScene == Scene::StageSelect)
        {
            window.setView(window.getDefaultView());
            window.clear(sf::Color(10, 10, 30));
            drawMenuBg();
            drawPanel(400.f, 100.f, 800.f, 600.f);
            sf::Text stageTitle(font, "Stage Select", 50);
            stageTitle.setPosition({600.f, 175.f});
            stageTitle.setFillColor(sf::Color::White);
            window.draw(stageTitle);

            int stageTotal = clearedStage + 1;
            adjustScroll(selectedStage - 1, stageTotal, stageScroll);
            int stageEnd = min(stageTotal, stageScroll + kVisibleRows);

            for (int i = stageScroll; i < stageEnd; i++)
            {
                int stageNo = i + 1;
                sf::Text stageText(font, "Stage " + to_string(stageNo), 40);
                stageText.setPosition({600.f, 250.f + (i - stageScroll) * 80.f});

                if (stageNo == selectedStage)
                    stageText.setFillColor(sf::Color::Cyan);
                else if (stageNo <= clearedStage)
                    stageText.setFillColor(sf::Color::White);
                else
                    stageText.setFillColor(sf::Color::Yellow);
                window.draw(stageText);
            }

            if (stageScroll > 0)
            {
                sf::Text up(font, "^", 28);
                up.setPosition({790.f, 205.f});
                window.draw(up);
            }
            if (stageEnd < stageTotal)
            {
                sf::Text down(font, "v", 28);
                down.setPosition({790.f, 545.f});
                window.draw(down);
            }

            sf::Text hint(font, "W/S: select  Enter: play", 24);
            hint.setPosition({600.f, 580.f});
            hint.setFillColor(sf::Color::Green);
            window.draw(hint);
            window.display();
        }

        // ゲームプレイ
        else if (currentScene == Scene::Playing)
        {
            bool died = false; // 死ぬごとにリセット
            // トラップ当たり判定
            if (!died)
            {
                for (auto &obj : objects)
                {
                    Trap *trap = dynamic_cast<Trap *>(obj.get());
                    if (trap && player->getBounds().findIntersection(trap->getBounds()))
                    {
                        die();
                        break;
                    }
                }
            }
            // 地面判定
            for (auto &obj : objects)
            {
                Ground *ground = dynamic_cast<Ground *>(obj.get());
                if (ground && player->getBounds().findIntersection(ground->getBounds()))
                {
                    if (player->velocityY >= 0)
                    {
                        player->Y = ground->Y - player->collisionHeight - player->collisionOffsetY;
                        player->velocityY = 0.f;
                        player->isGrounded = true;
                    }
                }
            }

            // 落下判定
            if (!died && player->Y > 900.f)
            {
                die();
                died = true;
                player->isGrounded = false;
            }

            // 地面が落ちる
            for (auto &obj : objects)
            {
                FallGround *fallGround = dynamic_cast<FallGround *>(obj.get());
                if (!fallGround)
                    continue;

                if (player->getBounds().findIntersection(fallGround->getBounds()))
                {
                    fallGround->isFalling = true; // 触れた瞬間に落ち始める
                    player->isGrounded = false;   // 足場にしないのでジャンプ不可
                }
            }

            // ゴール判定
            for (auto &obj : objects)
            {
                Goal *goal = dynamic_cast<Goal *>(obj.get());
                if (goal && player->getBounds().findIntersection(goal->getBounds()))
                {
                    bgm.stop();
                    clearSound.play();
                    saveManager.saveClearedStage(selectedStage);
                    gameClear = true;
                    currentScene = Scene::Clear;
                }
            }

            // 敵キャラ
            if (!died)
            {
                for (auto &obj : objects)
                {
                    NomalEnemy *enemy = dynamic_cast<NomalEnemy *>(obj.get());
                    if (enemy && player->getBounds().findIntersection(enemy->getBounds()))
                    {
                        die();
                        break;
                    }
                }
            }
            // 棘
            if (!died)
            {
                for (auto &obj : objects)
                {
                    SpikeTrap *spikeTrap = dynamic_cast<SpikeTrap *>(obj.get());
                    if (spikeTrap)
                    {
                        spikeTrap->update(player->X, player->Y);
                        if (spikeTrap->isActive && player->getBounds().findIntersection(spikeTrap->getBounds()))
                        {
                            die();
                            break;
                        }
                    }
                }
            }

            // 死亡中に２秒待ってリスポーン
            if (isDead && deathClock.getElapsedTime().asSeconds() >= 2.f)
            {
                respawn();
            }

            // キー入力
            if (!isDead)
            {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
                    player->right();
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
                    player->left();
                for (auto &obj : objects)
                    obj->update();
            }

            particleManager.update();

            // Viewの更新を先に行う
            view.setCenter({player->X + player->width / 2.f, 400.f});

            window.clear(sf::Color(15, 5, 25));

            // 背景はデフォルトViewで描画（常に画面全体に固定）
            window.setView(window.getDefaultView());
            bgSprite.setPosition({0.f, 0.f});
            float bgScaleX = 1600.f / bgTexture.getSize().x;
            float bgScaleY = 800.f / bgTexture.getSize().y;
            bgSprite.setScale({bgScaleX, bgScaleY});
            window.draw(bgSprite);

            // ゲームオブジェクトはゲームViewで描画
            view.setCenter({player->X + player->width / 2.f, 400.f});
            window.setView(view);

            for (auto &obj : objects)
            {
                Player *p = dynamic_cast<Player *>(obj.get());
                if (p && isDead)
                    continue;
                obj->draw(window);
            }
            particleManager.draw(window);

            // ---- 操作方法（画面に固定）----
            window.setView(window.getDefaultView());
            window.draw(controlsBox);
            window.draw(controlsText);

            deathText.setString("Deaths: " + to_string(deathCount));
            window.draw(deathText);

            window.display();
        }
    }

    return 0;
}