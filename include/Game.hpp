#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp> 
#include <vector>
#include <string>
#include "Enemy.hpp"

enum class GameState
{
    Splash,
    MainMenu,
    WorldMap,
    Gameplay,
    Museum,
    MuseumReward,
    Ending   
};

class Game
{
public:
    Game();
    void run();

private:
    void playBGM(sf::Music& music);

    // Core
    void initAssets();
    void processEvents();
    void update(sf::Time dt);
    void render();
    void updateHeroOrigin();

    // Level System
    void loadHero();
    void loadBackground();
    void loadRewardItem();
    void loadLevelAssets();
    void spawnLevelAssets();
    bool mLevelSpawned; 
    void checkCollisions();

    // Render helpers
    void renderSplash();
    void renderMainMenu();
    void renderWorldMap();
    void renderGameplay();
    void renderMuseum();
    void renderEnding();

    // Window
    sf::RenderWindow mWindow;
    GameState mCurrentState;

    // Progress
    int  mCurrentLevel;
    bool mLevelUnlocked[5];     
    bool mRewardUnlocked[5];   
    bool mQuestCompleted;

    // Player Stats
    float mPlayerHP;
    float mMaxHP;
    float mPlayerStamina;
    float mMaxStamina;

    bool  mIsAttacking;
    float mAttackTimer;
    float mAnimTimer;

    // Font & Text
    sf::Font mFont;
    sf::Font mFontCinzel;       
    sf::Text mQuestText;
    sf::Text mSplashPressText;  
    sf::Text mEndingText;       

    // Splash blink timer
    float mSplashTimer;          
    bool  mSplashTextVisible;
    float mBlinkTimer;

    // Enemy
    std::vector<Enemy> mEnemies;

    // minion baru boss
    bool mAllMinionsDefeated;

    // Sprites — Splash
    sf::Texture mTexSplashBg;
    sf::Texture mTexIslandLogo;
    sf::Sprite  mSplBgSprite;
    sf::Sprite  mIslandLogoSprite;

    // Sprites — Main Menu
    sf::Texture mTexMenuBg;
    sf::Texture mTexBtnPlay, mTexBtnPlayHover;
    sf::Texture mTexBtnMuseum, mTexBtnMuseumHover;
    sf::Texture mTexBtnExit, mTexBtnExitHover;
    sf::Texture mTexBtnExitMuseum, mTexBtnExitMuseumHover;
    sf::Sprite  mMenuBgSprite;
    sf::Sprite  mBtnPlaySprite;
    sf::Sprite  mBtnMuseumSprite;
    sf::Sprite  mBtnExitSprite;
    sf::Sprite mBtnExitMuseumSprite;

    // Sprites — World Map
    sf::Texture mTexMapClean;
    sf::Texture mTexJawaActive;
    sf::Texture mTexSumatera;
    sf::Texture mTexKalimantan;
    sf::Texture mTexSulawesi;
    sf::Texture mTexPapua;
    sf::Sprite  mMapCleanSprite;
    sf::Sprite  mJawaActiveSprite;
    sf::Sprite  mSumateraSprite;
    sf::Sprite  mKalimantanSprite;
    sf::Sprite  mSulawesiSprite;
    sf::Sprite  mPapuaSprite;

    // Sprites — Gameplay
    sf::Texture mTexGameplayBg;
    sf::Sprite  mGameplayBgSprite;

    // Hero animation textures 
    sf::Texture mTexHeroIdle;
    sf::Texture mTexHeroRun1;
    sf::Texture mTexHeroRun2;
    sf::Texture mTexHeroAttack1;
    sf::Texture mTexHeroAttack2;  
    sf::Texture mTexHeroDie;
    sf::Sprite  mHeroSprite;

    // HUD
    sf::Texture mTexHudBars;
    sf::Sprite  mHudBarsSprite;

    // Sprites — Museum
    sf::Texture mTexMuseumBg;
    sf::Sprite  mMuseumBgSprite;

    // Reward textures & sprites
    sf::Texture mTexReward[5];  
    sf::Sprite  mRewardSprite[5];

    //Ending
    sf::Texture mTexEndingBg;  
    sf::Sprite  mEndingBgSprite;

    // BGM 
    sf::Music mMusicMenu;
    sf::Music mMusicGameplay;
    sf::Music mMusicEnding;

    // SFX 
    sf::SoundBuffer mSfxAttackBuf;
    sf::SoundBuffer mSfxHitBuf;
    sf::SoundBuffer mSfxButtonBuf;
    sf::SoundBuffer mSfxLevelClearBuf;

    sf::Sound mSfxAttack;
    sf::Sound mSfxHit;
    sf::Sound mSfxButton;
    sf::Sound mSfxLevelClear;
};

#endif
