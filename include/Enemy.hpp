#ifndef ENEMY_HPP
#define ENEMY_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

enum class EnemyType
{
    Minion,
    Boss
};

enum class EnemyState
{
    Moving,
    Attacking,
    Dead
};

class Enemy
{
public:
    Enemy(
        EnemyType type,
        int       level,
        float     startX,
        float     startY
    );

    ~Enemy() = default;

    void update(float deltaTime, const sf::Vector2f& playerPos);
    void draw(sf::RenderWindow& window);

    void  takeDamage(float damage);
    bool  checkAndResetDamageTrigger();

    bool  isDead()           const;
    bool  isReadyToDestroy() const;
    float getDamage()        const;
    EnemyType getType()      const;

    sf::Sprite&    getSprite();
    sf::FloatRect  getGlobalBounds() const;

private:
    void loadTextures();
    void updateOrigin();

    EnemyType  mType;
    EnemyState mState;
    int        mLevel;

    sf::Sprite mSprite;

    std::vector<sf::Texture> mMoveTextures;
    std::vector<sf::Texture> mAttackTextures;
    sf::Texture              mDeadTexture;

    int   mCurrentFrame;
    float mAnimTimer;

    float mHP;
    float mMaxHP;
    float mSpeed;
    float mDamage;

    float mDeadTimer;
    bool  mReadyDestroy;
    bool  mDamageTriggered;
};

#endif
