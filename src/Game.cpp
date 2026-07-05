#include "Game.hpp"
#include <iostream>
#include <cmath>

//  Constructor
Game::Game()
: mWindow(
    sf::VideoMode(1280, 720),
    "Arkapada : Nusantara Chronicles",
    sf::Style::Titlebar | sf::Style::Close
  ),
  mCurrentState(GameState::Splash),
  mCurrentLevel(1),
  mQuestCompleted(false),
  mLevelSpawned(false),
  mAllMinionsDefeated(false),
  mPlayerHP(100.f),    mMaxHP(100.f),
  mPlayerStamina(100.f), mMaxStamina(100.f),
  mIsAttacking(false),
  mAttackTimer(0.f),
  mAnimTimer(0.f),
  mSplashTimer(0.f),
  mSplashTextVisible(true),
  mBlinkTimer(0.f)
{
    mWindow.setFramerateLimit(60);

    sf::View view(sf::FloatRect(0, 0, 1920, 1080));
    mWindow.setView(view);

    for (int i = 0; i < 5; i++)
    {
        mLevelUnlocked[i]  = false;
        mRewardUnlocked[i] = false;   
    }
    mLevelUnlocked[0] = true; 

    initAssets();
}

void Game::playBGM(sf::Music& music)
{
    mMusicMenu.stop();
    mMusicGameplay.stop();
    mMusicEnding.stop();
    music.play();
}

void Game::initAssets()
{
    // Audio
    // BGM
    mMusicMenu.openFromFile("assets/audio/bgm_menu.ogg");
    mMusicMenu.setLoop(true);
    mMusicMenu.setVolume(60.f);

    mMusicGameplay.openFromFile("assets/audio/bgm_gameplay.ogg");
    mMusicGameplay.setLoop(true);
    mMusicGameplay.setVolume(70.f);

    mMusicEnding.openFromFile("assets/audio/bgm_ending.ogg");
    mMusicEnding.setLoop(false);
    mMusicEnding.setVolume(80.f);

    // SFX
    mSfxAttackBuf.loadFromFile("assets/audio/sfx_attack.ogg");
    mSfxAttack.setBuffer(mSfxAttackBuf);

    mSfxHitBuf.loadFromFile("assets/audio/sfx_hit.ogg");
    mSfxHit.setBuffer(mSfxHitBuf);

    mSfxButtonBuf.loadFromFile("assets/audio/sfx_button.ogg");
    mSfxButton.setBuffer(mSfxButtonBuf);

    mSfxLevelClearBuf.loadFromFile("assets/audio/sfx_level_clear.ogg");
    mSfxLevelClear.setBuffer(mSfxLevelClearBuf);

    // Mulai BGM menu
    mMusicMenu.play();

    // Splash
    mTexSplashBg.loadFromFile("assets/images/bg_empty_splash.png");
    mSplBgSprite.setTexture(mTexSplashBg);

    mTexIslandLogo.loadFromFile("assets/images/island_logo.png");
    mIslandLogoSprite.setTexture(mTexIslandLogo);
    mIslandLogoSprite.setOrigin(mIslandLogoSprite.getLocalBounds().width  / 2.f, 
        mIslandLogoSprite.getLocalBounds().height / 2.f);
    mIslandLogoSprite.setPosition(960.f, 440.f);

    // Font
    if (!mFontCinzel.loadFromFile("assets/fonts/Cinzel-Regular.ttf"))
        std::cerr << "[Game] Gagal load Cinzel-Regular.ttf\n";

    if (!mFont.loadFromFile("assets/fonts/CrimsonPro-Regular.ttf"))
        std::cerr << "[Game] Gagal load CrimsonPro-Regular.ttf\n";

    mSplashPressText.setFont(mFont);
    mSplashPressText.setString("PRESS SPACE TO CONTINUE");
    mSplashPressText.setCharacterSize(36);
    mSplashPressText.setFillColor(sf::Color::White);
    mSplashPressText.setLetterSpacing(2.f);
    {
        sf::FloatRect r = mSplashPressText.getLocalBounds();
        mSplashPressText.setOrigin(r.width / 2.f, r.height / 2.f);
        mSplashPressText.setPosition(960.f, 870.f);
    }

    // Main Menu 
    mTexMenuBg.loadFromFile("assets/images/bg_main_menu.png");
    mMenuBgSprite.setTexture(mTexMenuBg);

    mTexBtnPlay.loadFromFile("assets/images/btn_play.png");
    mTexBtnPlayHover.loadFromFile("assets/images/btn_play_hover.png");
    mTexBtnMuseum.loadFromFile("assets/images/btn_museum.png");
    mTexBtnMuseumHover.loadFromFile("assets/images/btn_museum_hover.png");
    mTexBtnExit.loadFromFile("assets/images/btn_exit.png");
    mTexBtnExitHover.loadFromFile("assets/images/btn_exit_hover.png");
    mTexBtnExitMuseum.loadFromFile("assets/images/btn_exit_museum.png");
    mTexBtnExitMuseumHover.loadFromFile("assets/images/btn_exit_museum_hover.png");
    mBtnExitMuseumSprite.setTexture(mTexBtnExitMuseum);
    mBtnExitMuseumSprite.setPosition(30.f,30.f);

    mBtnPlaySprite.setTexture(mTexBtnPlay);
    mBtnMuseumSprite.setTexture(mTexBtnMuseum);
    mBtnExitSprite.setTexture(mTexBtnExit);

    auto centerX = [&](sf::Sprite& s) {
        return 960.f - s.getGlobalBounds().width / 2.f;
    };
    mBtnPlaySprite.setPosition(centerX(mBtnPlaySprite),     650.f);
    mBtnMuseumSprite.setPosition(centerX(mBtnMuseumSprite), 760.f);
    mBtnExitSprite.setPosition(centerX(mBtnExitSprite),     870.f);

    // World Map
    mTexMapClean.loadFromFile("assets/images/bg_map_clean.png");
    mMapCleanSprite.setTexture(mTexMapClean);

    mTexJawaActive.loadFromFile("assets/images/island_jawa_active.png");
    mTexSumatera.loadFromFile("assets/images/island_sumatera_active.png");
    mTexKalimantan.loadFromFile("assets/images/island_kalimantan_active.png");
    mTexSulawesi.loadFromFile("assets/images/island_sulawesi_active.png");
    mTexPapua.loadFromFile("assets/images/island_papua_active.png");

    mJawaActiveSprite.setTexture(mTexJawaActive);
    mSumateraSprite.setTexture(mTexSumatera);
    mKalimantanSprite.setTexture(mTexKalimantan);
    mSulawesiSprite.setTexture(mTexSulawesi);
    mPapuaSprite.setTexture(mTexPapua);

    mJawaActiveSprite.setPosition(0, 0);
    mSumateraSprite.setPosition(0, 0);
    mKalimantanSprite.setPosition(0, 0);
    mSulawesiSprite.setPosition(0, 0);
    mPapuaSprite.setPosition(0, 0);

    auto lockColor = sf::Color(60, 60, 60, 200);
    mSumateraSprite.setColor(lockColor);
    mKalimantanSprite.setColor(lockColor);
    mSulawesiSprite.setColor(lockColor);
    mPapuaSprite.setColor(lockColor);

    // HUD
    mTexHudBars.loadFromFile("assets/images/hud_bars.png");
    mHudBarsSprite.setTexture(mTexHudBars);
    mHudBarsSprite.setPosition(40.f, 40.f);

    // Quest Text
    mQuestText.setFont(mFontCinzel);
    mQuestText.setCharacterSize(28);
    mQuestText.setFillColor(sf::Color::Yellow);
    mQuestText.setOutlineColor(sf::Color::Black);
    mQuestText.setOutlineThickness(2);
    mQuestText.setPosition(60.f, 150.f);

    // Museum
    mTexMuseumBg.loadFromFile("assets/images/bg_museum.png");
    mMuseumBgSprite.setTexture(mTexMuseumBg);

    // Ending
    mTexEndingBg.loadFromFile("assets/images/bg_ending.png"); 
    mEndingBgSprite.setTexture(mTexEndingBg);

    const std::string rewardFiles[5] = {
        "assets/images/item_keris.png",
        "assets/images/item_lv2.png",
        "assets/images/item_lv3.png",
        "assets/images/item_lv4.png",
        "assets/images/item_lv5.png"
    };
    // Posisi reward
    const sf::Vector2f rewardPos[5] = {
        {530.f, 450.f}, {960.f, 450.f}, {1390.f, 450.f}, {745.f, 850.f}, {1175.f, 850.f}
    };

    for (int i = 0; i < 5; i++)
    {
        if (!mTexReward[i].loadFromFile(rewardFiles[i]))
            std::cerr << "[Game] Gagal load reward: " << rewardFiles[i] << "\n";

        mRewardSprite[i].setTexture(mTexReward[i]);
        mRewardSprite[i].setScale(0.8f, 0.8f);

        sf::FloatRect b = mRewardSprite[i].getLocalBounds();
        mRewardSprite[i].setOrigin(b.width / 2.f, b.height / 2.f);
        mRewardSprite[i].setPosition(rewardPos[i]);
    }

    // Ending Text
    mEndingText.setFont(mFontCinzel);
    mEndingText.setCharacterSize(52);
    mEndingText.setFillColor(sf::Color(243, 239, 224));
    mEndingText.setOutlineColor(sf::Color::Black);
    mEndingText.setOutlineThickness(3);
    mEndingText.setString("Selamat! Nusantara telah dipulihkan.");
    {
        sf::FloatRect r = mEndingText.getLocalBounds();
        mEndingText.setOrigin(r.width / 2.f, r.height / 2.f);
        mEndingText.setPosition(960.f, 200.f);
    }

    loadLevelAssets();
}

void Game::updateHeroOrigin()
{
    sf::FloatRect b = mHeroSprite.getLocalBounds();
    mHeroSprite.setOrigin(b.width / 2.f, b.height);
}

//  loadHero 
void Game::loadHero()
{
    const std::string heroes[5] = {
        "wira", "badak", "monyet", "maleo", "kasuari"
    };
    const std::string h = heroes[mCurrentLevel - 1];

    mTexHeroIdle.loadFromFile("assets/images/" + h + "_idle.png");
    mTexHeroRun1.loadFromFile("assets/images/" + h + "_run1.png");
    mTexHeroRun2.loadFromFile("assets/images/" + h + "_run2.png");
    mTexHeroDie.loadFromFile ("assets/images/" + h + "_die.png");

    if (mCurrentLevel == 1)
    {
        mTexHeroAttack1.loadFromFile("assets/images/wira_attack.png");
        mTexHeroAttack2.loadFromFile("assets/images/wira_attack.png");
    }
    else
    {
        mTexHeroAttack1.loadFromFile("assets/images/" + h + "_attack1.png");
        mTexHeroAttack2.loadFromFile("assets/images/" + h + "_attack2.png");
    }

    mHeroSprite.setTexture(mTexHeroIdle);
    sf::FloatRect b = mHeroSprite.getLocalBounds();
    mHeroSprite.setOrigin(b.width / 2.f, b.height);
    mHeroSprite.setScale(0.9f, 0.9f);
    mHeroSprite.setPosition(200.f, 925.f);
}

void Game::loadBackground()
{
    const std::string bgs[5] = {
        "assets/images/bg_level_jawa.png",
        "assets/images/bg_level_sumatera.png",
        "assets/images/bg_level_kalimantan.png",
        "assets/images/bg_level_sulawesi.png",
        "assets/images/bg_level_papua.png"
    };
    mTexGameplayBg.loadFromFile(bgs[mCurrentLevel - 1]);
    mGameplayBgSprite.setTexture(mTexGameplayBg);
}

void Game::loadLevelAssets()
{
    loadHero();
    loadBackground();

    mPlayerHP       = mMaxHP;
    mPlayerStamina  = mMaxStamina;
    mQuestCompleted = false;
    mAllMinionsDefeated = false;

    mQuestText.setString(
        "LEVEL " + std::to_string(mCurrentLevel) + " : Kalahkan semua musuh!"
    );
}

//  spawnLevelAssets 
void Game::spawnLevelAssets()
{
    mLevelSpawned = true;
    loadLevelAssets();
    mEnemies.clear();

    mHeroSprite.setPosition(200.f, 925.f);
    mIsAttacking = false;
    mAttackTimer = 0.f;
    mAnimTimer   = 0.f;

    // minion 
    const int MINION_COUNT = 3;
    for (int i = 0; i < MINION_COUNT; i++)
    {
        float x = 700.f + i * 200.f;
        mEnemies.emplace_back(EnemyType::Minion, mCurrentLevel, x, 925.f);
    }

    // Boss 
    mEnemies.emplace_back(EnemyType::Boss, mCurrentLevel, 1850.f, 925.f);
}

void Game::checkCollisions()
{
    sf::FloatRect playerBounds = mHeroSprite.getGlobalBounds();

    for (auto it = mEnemies.begin(); it != mEnemies.end(); )
    {
        // Hapus musuh yang sudah mati
        if (it->isDead())
        {
            if (it->isReadyToDestroy())
            {
                it = mEnemies.erase(it);
                continue;
            }
            ++it;
            continue;
        }

        if (playerBounds.intersects(it->getGlobalBounds()))
        {
            // Hero menyerang
            if (mIsAttacking)
            {
                it->takeDamage(25.f);
            }

            // Enemy menyerang hero
            if (it->checkAndResetDamageTrigger())
            {
                mSfxHit.play();
                mPlayerHP -= it->getDamage();
                if (mPlayerHP < 0.f) mPlayerHP = 0.f;

                mHeroSprite.setTexture(mTexHeroDie);

                // respawn
                if (mPlayerHP <= 0.f)
                {
                    spawnLevelAssets();
                    return;
                }
            }
        }
        ++it;
    }

    // Cek apakah semua minion sudah mati 
    bool anyMinionAlive = false;
    bool bossAlive      = false;
    for (auto& e : mEnemies)
    {
        if (!e.isDead())
        {
            if (e.getType() == EnemyType::Minion) anyMinionAlive = true;
            if (e.getType() == EnemyType::Boss)   bossAlive      = true;
        }
    }

    if (!anyMinionAlive && !mAllMinionsDefeated)
    {
        mAllMinionsDefeated = true;
        mQuestText.setString("LEVEL " + std::to_string(mCurrentLevel) + " : Kalahkan Boss!");
    }

    if (mEnemies.empty())
    {
        if (!mLevelSpawned) return;
        mLevelSpawned = false;
        mSfxLevelClear.play();
        mRewardUnlocked[mCurrentLevel - 1] = true;

        if (mCurrentLevel < 5)
        {
            // Unlock pulau berikutnya
            mLevelUnlocked[mCurrentLevel] = true;

            sf::Sprite* islandSprites[5] = {
                &mJawaActiveSprite, &mSumateraSprite,
                &mKalimantanSprite, &mSulawesiSprite, &mPapuaSprite
            };
            islandSprites[mCurrentLevel]->setColor(sf::Color::White);

            mCurrentLevel++;
            loadLevelAssets();
            mCurrentState = GameState::MuseumReward;  
        }
        else
        {
            mCurrentState = GameState::Ending;
            playBGM(mMusicEnding);   
        }
    }
}

void Game::processEvents()
{
    sf::Event event;
    while (mWindow.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            mWindow.close();

        sf::Vector2f mouse = mWindow.mapPixelToCoords(
            sf::Mouse::getPosition(mWindow));

        // Keyboard
        if (event.type == sf::Event::KeyPressed)
        {
            // Splash ke Main Menu
            if (mCurrentState == GameState::Splash &&
                event.key.code == sf::Keyboard::Space)
            {
                mCurrentState = GameState::MainMenu;
            }

            // Gameplay
            else if (mCurrentState == GameState::Gameplay)
            {
                if (event.key.code == sf::Keyboard::Escape)
                    mCurrentState = GameState::WorldMap;

                if (event.key.code == sf::Keyboard::J &&
                    !mIsAttacking && mPlayerStamina >= 20.f)
                {
                    mSfxAttack.play();
                    mIsAttacking  = true;
                    mAttackTimer  = 0.f;
                    mPlayerStamina -= 20.f;
                    mHeroSprite.setTexture(mTexHeroAttack1);
                }
            }

            // Museum
            else if (mCurrentState == GameState::Museum)
            {
                if (event.key.code == sf::Keyboard::Escape)
                    mCurrentState = GameState::MainMenu;
                }
                if(mBtnExitMuseumSprite.getGlobalBounds().contains(mouse))
                {
                    mBtnExitMuseumSprite.setTexture(
                        mTexBtnExitMuseumHover);
                }
                else
                {
                    mBtnExitMuseumSprite.setTexture(
                        mTexBtnExitMuseum);
                }
        }

        // Mouse 
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left)
        {
            // Main Menu
            if (mCurrentState == GameState::MainMenu)
            {
                if (mBtnPlaySprite.getGlobalBounds().contains(mouse))
                {
                    mSfxButton.play();       
                    mCurrentState = GameState::WorldMap;
                }

                else if (mBtnMuseumSprite.getGlobalBounds().contains(mouse))
                    mCurrentState = GameState::Museum;

                else if (mBtnExitSprite.getGlobalBounds().contains(mouse))
                    mWindow.close();
            }

            // World Map
            else if (mCurrentState == GameState::WorldMap)
            {
                struct IslandHit {
                    sf::FloatRect rect;
                    int           level;
                    int           idx;
                };

                IslandHit islands[5] = {
                    { {490,  678, 374, 135}, 1, 0 },   // Jawa
                    { {102,  250, 423, 454}, 2, 1 },   // Sumatera
                    { {614,  217, 407, 416}, 3, 2 },   // Kalimantan
                    { {967,  397, 285, 307}, 4, 3 },   // Sulawesi
                    { {1412, 471, 407, 337}, 5, 4 },   // Papua
                };

                for (auto& isl : islands)
                {
                    if (mLevelUnlocked[isl.idx] && isl.rect.contains(mouse))
                    {
                        mCurrentLevel = isl.level;
                        spawnLevelAssets();
                        mCurrentState = GameState::Gameplay;
                        playBGM(mMusicGameplay); 
                        break;
                    }
                }
            }

            else if (mCurrentState == GameState::Museum)
            {
                if (mBtnExitMuseumSprite.getGlobalBounds().contains(mouse))
                {
                    mCurrentState = GameState::MainMenu;
                    playBGM(mMusicMenu);  
                }
            }

            else if (mCurrentState == GameState::MuseumReward)
            {
                if (mBtnExitMuseumSprite.getGlobalBounds().contains(mouse))
                {
                    mCurrentState = GameState::WorldMap;
                }
            }

            // Ending
            else if (mCurrentState == GameState::Ending)
            {
                sf::FloatRect btnRestart(660.f, 320.f, 240.f, 70.f);
                sf::FloatRect btnExit   (1020.f, 320.f, 240.f, 70.f);

                if (btnRestart.contains(mouse))
                {
                    // Reset 
                    mCurrentLevel = 1;
                    for (int i = 0; i < 5; i++)
                    {
                        mLevelUnlocked[i]  = false;
                        mRewardUnlocked[i] = false;
                    }
                    mLevelUnlocked[0] = true;

                    // Reset tint pulau
                    auto lockColor = sf::Color(60, 60, 60, 200);
                    mSumateraSprite.setColor(lockColor);
                    mKalimantanSprite.setColor(lockColor);
                    mSulawesiSprite.setColor(lockColor);
                    mPapuaSprite.setColor(lockColor);

                    loadLevelAssets();
                    mCurrentState = GameState::MainMenu;
                }
                else if (btnExit.contains(mouse))
                {
                    mWindow.close();
                }
            }
        }
    }
}

void Game::update(sf::Time deltaTime)
{
    float dt = deltaTime.asSeconds();

    sf::Vector2f mouse = mWindow.mapPixelToCoords(
        sf::Mouse::getPosition(mWindow));

    // Splash
    if (mCurrentState == GameState::Splash)
    {
        mSplashTimer += dt;

        mIslandLogoSprite.setPosition(
            960.f,
            440.f + std::sin(mSplashTimer * 2.f) * 10.f
        );

        mBlinkTimer += dt;
        if (mBlinkTimer >= 0.5f)
        {
            mSplashTextVisible = !mSplashTextVisible;
            mBlinkTimer = 0.f;
        }
        mSplashPressText.setFillColor(
            mSplashTextVisible
            ? sf::Color::White
            : sf::Color::Transparent
        );
    }

    // Main Menu 
    else if (mCurrentState == GameState::MainMenu)
    {
        mBtnPlaySprite.setTexture(
            mBtnPlaySprite.getGlobalBounds().contains(mouse)
            ? mTexBtnPlayHover : mTexBtnPlay);

        mBtnMuseumSprite.setTexture(
            mBtnMuseumSprite.getGlobalBounds().contains(mouse)
            ? mTexBtnMuseumHover : mTexBtnMuseum);

        mBtnExitSprite.setTexture(
            mBtnExitSprite.getGlobalBounds().contains(mouse)
            ? mTexBtnExitHover : mTexBtnExit);
    }

    if (mCurrentState == GameState::Museum || mCurrentState == GameState::MuseumReward)
    {
        if (mBtnExitMuseumSprite.getGlobalBounds().contains(mouse))
        {
            mBtnExitMuseumSprite.setTexture(mTexBtnExitMuseumHover);
        }
        else
        {
            mBtnExitMuseumSprite.setTexture(mTexBtnExitMuseum);
        }
    }

    // Gameplay 
    else if (mCurrentState == GameState::Gameplay)
    {
        bool moving = false;

        if (!mIsAttacking)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            {
                mHeroSprite.move(6.f, 0.f);
                mHeroSprite.setScale(0.9f, 0.9f);  
                moving = true;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
            {
                mHeroSprite.move(-6.f, 0.f);
                mHeroSprite.setScale(-0.9f, 0.9f);  
                moving = true;
            }
        }

        // Batas map
        sf::Vector2f pos = mHeroSprite.getPosition();
        pos.x = std::max(50.f, std::min(pos.x, 1870.f));
        mHeroSprite.setPosition(pos);

        // Attack animation
        if (mIsAttacking)
        {
            mAttackTimer += dt;
            if (mAttackTimer < 0.15f)
            {
                mHeroSprite.setTexture(mTexHeroAttack1);
                updateHeroOrigin();                  
            }
            else if (mAttackTimer < 0.30f)
            {
                mHeroSprite.setTexture(mTexHeroAttack2);
                updateHeroOrigin();            
            }
            else
            {
                mIsAttacking = false;
                mAttackTimer = 0.f;
                mHeroSprite.setTexture(mTexHeroIdle);
                updateHeroOrigin();                   
            }
        }
        else
        {
            if (moving)
            {
                mAnimTimer += dt;
                if (mAnimTimer < 0.15f)
                {
                    mHeroSprite.setTexture(mTexHeroRun1);
                    updateHeroOrigin();               
                }
                else if (mAnimTimer < 0.30f)
                {
                    mHeroSprite.setTexture(mTexHeroRun2);
                    updateHeroOrigin();     
                }
                else
                {
                    mAnimTimer = 0.f;
                }
            }
            else
            {
                mHeroSprite.setTexture(mTexHeroIdle);
                updateHeroOrigin(); 
                // Regenerasi stamina saat idle
                if (mPlayerStamina < mMaxStamina)
                {
                    mPlayerStamina = std::min(
                        mPlayerStamina + 20.f * dt, mMaxStamina);
                }
            }
        }

        // Update semua enemy
        for (auto& enemy : mEnemies)
            enemy.update(dt, mHeroSprite.getPosition());

        // Cek tabrakan + kondisi menang
        checkCollisions();
    }
}

void Game::renderSplash()
{
    mWindow.draw(mSplBgSprite);
    mWindow.draw(mIslandLogoSprite);
    mWindow.draw(mSplashPressText);  
}

void Game::renderMainMenu()
{
    mWindow.draw(mMenuBgSprite);
    mWindow.draw(mBtnPlaySprite);
    mWindow.draw(mBtnMuseumSprite);
    mWindow.draw(mBtnExitSprite);
}

void Game::renderWorldMap()
{
    mWindow.draw(mMapCleanSprite);

    mWindow.draw(mJawaActiveSprite);

    mWindow.draw(mSumateraSprite);
    mWindow.draw(mKalimantanSprite);
    mWindow.draw(mSulawesiSprite);
    mWindow.draw(mPapuaSprite);
}

void Game::renderGameplay()
{
    mWindow.draw(mGameplayBgSprite);

    for (auto& enemy : mEnemies)
        enemy.draw(mWindow);

    mWindow.draw(mHeroSprite);

    // HUD
    mWindow.draw(mHudBarsSprite);

    // HP bar
    sf::RectangleShape hpBar(
        sf::Vector2f((mPlayerHP / mMaxHP) * 230.f, 18.f));
    hpBar.setFillColor(sf::Color(46, 204, 113));
    hpBar.setPosition(173.f, 55.f);
    mWindow.draw(hpBar);

    // Stamina bar
    sf::RectangleShape stBar(
        sf::Vector2f((mPlayerStamina / mMaxStamina) * 230.f, 18.f));
    stBar.setFillColor(sf::Color(241, 196, 15));
    stBar.setPosition(173.f, 89.f);
    mWindow.draw(stBar);

    mWindow.draw(mQuestText);
}

void Game::renderMuseum()
{
    mWindow.draw(mMuseumBgSprite);
    mWindow.draw(mBtnExitMuseumSprite);

    for (int i = 0; i < 5; i++)
    {
        if (mRewardUnlocked[i])
        {
            mRewardSprite[i].setColor(sf::Color::White);        // warna
        }
        else
        {
            mRewardSprite[i].setColor(sf::Color(40, 40, 40, 180)); // gelap
        }
        mWindow.draw(mRewardSprite[i]);
    }
}

void Game::renderEnding()
{
    mWindow.draw(mEndingBgSprite);

    // Teks selamat
    mWindow.draw(mEndingText);

    // Tombol "Main Lagi"
    sf::RectangleShape btnRestart(sf::Vector2f(240.f, 70.f));
    btnRestart.setFillColor(sf::Color(50, 120, 50));
    btnRestart.setPosition(660.f, 320.f);
    mWindow.draw(btnRestart);

    sf::Text txtRestart;
    txtRestart.setFont(mFont);
    txtRestart.setString("Main Lagi");
    txtRestart.setCharacterSize(30);
    txtRestart.setFillColor(sf::Color::White);
    sf::FloatRect rb = txtRestart.getLocalBounds();
    txtRestart.setOrigin(rb.width / 2.f, rb.height / 2.f);
    txtRestart.setPosition(660.f + 120.f, 320.f + 35.f);
    mWindow.draw(txtRestart);

    // Tombol "Keluar"
    sf::RectangleShape btnExit(sf::Vector2f(240.f, 70.f));
    btnExit.setFillColor(sf::Color(120, 40, 40));
    btnExit.setPosition(1020.f, 320.f);
    mWindow.draw(btnExit);

    sf::Text txtExit;
    txtExit.setFont(mFont);
    txtExit.setString("Keluar");
    txtExit.setCharacterSize(30);
    txtExit.setFillColor(sf::Color::White);
    sf::FloatRect eb = txtExit.getLocalBounds();
    txtExit.setOrigin(eb.width / 2.f, eb.height / 2.f);
    txtExit.setPosition(1020.f + 120.f, 320.f + 35.f);
    mWindow.draw(txtExit);
}

void Game::render()
{
    mWindow.clear();

    switch (mCurrentState)
    {
        case GameState::Splash:   renderSplash();   break;
        case GameState::MainMenu: renderMainMenu(); break;
        case GameState::WorldMap: renderWorldMap(); break;
        case GameState::Gameplay: renderGameplay(); break;
        case GameState::Museum:
        {
            mWindow.draw(mMuseumBgSprite);
            mWindow.draw(mBtnExitMuseumSprite); 
            renderMuseum();
            break;
        }
        case GameState::MuseumReward:
        {
            mWindow.draw(mMuseumBgSprite);
            mWindow.draw(mBtnExitMuseumSprite);
            renderMuseum(); 
            break;
        }
        case GameState::Ending:   renderEnding();   break;
    }

    mWindow.display();
}

void Game::run()
{
    sf::Clock clock;
    while (mWindow.isOpen())
    {
        sf::Time dt = clock.restart();
        processEvents();
        update(dt);
        render();
    }
}
