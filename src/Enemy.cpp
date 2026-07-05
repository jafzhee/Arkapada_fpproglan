#include "Enemy.hpp"

#include <cmath>
#include <iostream>

Enemy::Enemy(
    EnemyType type,
    int       level,
    float     startX,
    float     startY
)
: mType(type),
  mLevel(level),
  mState(EnemyState::Moving),
  mCurrentFrame(0),
  mAnimTimer(0.f),
  mDeadTimer(0.f),
  mReadyDestroy(false),
  mDamageTriggered(false)
{
    loadTextures();

    if (mType == EnemyType::Minion)
    {
        mHP    = 40.f + (level - 1) * 20.f;
        mSpeed = 2.5f + level * 0.2f;
        mDamage = 10.f + level * 4.f;
        mSprite.setScale(0.9f, 0.9f);
    }
    else  // Boss
    {
        mHP    = 220.f + (level - 1) * 80.f;
        mSpeed = 1.5f;
        mDamage = 25.f + level * 8.f;
        mSprite.setScale(1.5f, 1.5f);
    }

    mMaxHP = mHP;

    if (!mMoveTextures.empty())
        mSprite.setTexture(mMoveTextures[0]);

    updateOrigin();
    mSprite.setPosition(startX, startY);
}

// ---------------------------------------------------------------------------
void Enemy::loadTextures()
// ---------------------------------------------------------------------------
{
    std::string prefix;

    if (mType == EnemyType::Minion)
    {
        switch (mLevel)
        {
            case 1: prefix = "siluman_celeng"; break;
            case 2: prefix = "minion_lv2";     break;
            case 3: prefix = "minion_lv3";     break;
            case 4: prefix = "minion_lv4";     break;
            case 5: prefix = "minion_lv5";     break;
            default: prefix = "siluman_celeng"; break;
        }
    }
    else
    {
        switch (mLevel)
        {
            case 1: prefix = "buto_ijo"; break;
            case 2: prefix = "boss_lv2"; break;
            case 3: prefix = "boss_lv3"; break;
            case 4: prefix = "boss_lv4"; break;
            case 5: prefix = "boss_lv5"; break;
            default: prefix = "buto_ijo"; break;
        }
    }

    mMoveTextures.clear();
    mAttackTextures.clear();

    // Move frames
    for (int i = 1; i <= 2; i++)
    {
        sf::Texture tex;
        std::string path = "assets/images/" + prefix + "_move" + std::to_string(i) + ".png";
        if (!tex.loadFromFile(path))
            std::cerr << "[Enemy] Gagal load: " << path << "\n";
        mMoveTextures.push_back(std::move(tex));
    }

    // Attack frames
    for (int i = 1; i <= 2; i++)
    {
        sf::Texture tex;
        std::string path = "assets/images/" + prefix + "_attack" + std::to_string(i) + ".png";
        if (!tex.loadFromFile(path))
            std::cerr << "[Enemy] Gagal load: " << path << "\n";
        mAttackTextures.push_back(std::move(tex));
    }

    // [FIX] siluman_celeng memakai "_dead", bukan "_died"
    std::string diedSuffix = (mLevel == 1 && mType == EnemyType::Minion) ? "_dead" : "_died";
    std::string deadPath = "assets/images/" + prefix + diedSuffix + ".png";
    if (!mDeadTexture.loadFromFile(deadPath))
        std::cerr << "[Enemy] Gagal load: " << deadPath << "\n";
}

// ---------------------------------------------------------------------------
void Enemy::update(float deltaTime, const sf::Vector2f& playerPos)
// ---------------------------------------------------------------------------
{
    if (mState == EnemyState::Dead)
    {
        mSprite.setTexture(mDeadTexture);
        mDeadTimer += deltaTime;
        if (mDeadTimer > 2.0f)
            mReadyDestroy = true;
        return;
    }

    float dx       = playerPos.x - mSprite.getPosition().x;
    float distance = std::abs(dx);

    float attackRange = (mType == EnemyType::Boss) ? 120.f : 70.f;
    float detectRange = (mType == EnemyType::Boss) ? 900.f : 600.f;

    if (distance < attackRange)
        mState = EnemyState::Attacking;
    else if (distance < detectRange)
        mState = EnemyState::Moving;

    // Pergerakan
    if (mState == EnemyState::Moving)
    {
        float dir = (dx > 0) ? 1.f : -1.f;
        mSprite.move(dir * mSpeed, 0.f);

        // Flip sprite sesuai arah
        float scaleX = std::abs(mSprite.getScale().x);
        mSprite.setScale((dx > 0) ? -scaleX : scaleX, mSprite.getScale().y);
    }

    // Animasi
    mAnimTimer += deltaTime;

    if (mState == EnemyState::Moving && mAnimTimer > 0.15f)
    {
        mCurrentFrame = (mCurrentFrame + 1) % (int)mMoveTextures.size();
        mSprite.setTexture(mMoveTextures[mCurrentFrame]);
        updateOrigin();
        mAnimTimer = 0.f;
    }
    else if (mState == EnemyState::Attacking && mAnimTimer > 0.20f)
    {
        mCurrentFrame++;

        if (mCurrentFrame >= (int)mAttackTextures.size())
        {
            mCurrentFrame = 0;
            mState = EnemyState::Moving;
        }
        else
        {
            mSprite.setTexture(mAttackTextures[mCurrentFrame]);
            updateOrigin();

            // Frame ke-1 adalah frame hit
            if (mCurrentFrame == 1)
                mDamageTriggered = true;
        }

        mAnimTimer = 0.f;
    }
}

// ---------------------------------------------------------------------------
void Enemy::draw(sf::RenderWindow& window)
{
    window.draw(mSprite);
}

void Enemy::takeDamage(float damage)
{
    if (mState == EnemyState::Dead) return;

    mHP -= damage;
    if (mHP <= 0.f)
    {
        mHP    = 0.f;
        mState = EnemyState::Dead;
        mSprite.setTexture(mDeadTexture);
        updateOrigin();
    }
}

bool Enemy::checkAndResetDamageTrigger()
{
    if (mDamageTriggered) { mDamageTriggered = false; return true; }
    return false;
}

bool      Enemy::isDead()           const { return mState == EnemyState::Dead; }
bool      Enemy::isReadyToDestroy() const { return mReadyDestroy; }
float     Enemy::getDamage()        const { return mDamage; }
EnemyType Enemy::getType()          const { return mType; }

sf::Sprite&   Enemy::getSprite()         { return mSprite; }
sf::FloatRect Enemy::getGlobalBounds()   const { return mSprite.getGlobalBounds(); }

void Enemy::updateOrigin()
{
    sf::FloatRect b = mSprite.getLocalBounds();
    mSprite.setOrigin(b.width / 2.f, b.height);
}
