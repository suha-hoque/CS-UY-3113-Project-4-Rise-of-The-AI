/**
* Author: Suha Hoque
* Assignment: Rise of the AI
* Date due: 2026-04-04, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "LevelC.h"

extern int gLives;
extern int gCoinsCollected;

LevelC::LevelC() : Scene{{0.0f}, "#87CEEB"} {}

LevelC::LevelC(Vector2 origin, const char *bgHexCode) : Scene{origin, bgHexCode} {}

LevelC::~LevelC() { shutdown(); }

void LevelC::initialise()
{
    mGameState.nextSceneID = -1;

    mGameState.coinSound = LoadSound("assets/audio/coin.wav");
    mGameState.hitSound = LoadSound("assets/audio/hit.wav");
    mGameState.checkpointSound = LoadSound("assets/audio/checkpoint.wav");

    mGameState.map = new Map(
        LEVEL_WIDTH,
        LEVEL_HEIGHT,
        (unsigned int *) mLevelData,
        "assets/game/tileset.png",
        TILE_DIMENSION,
        3, 3,
        mOrigin
    );

    std::map<Direction, std::vector<int>> playerAnimationAtlas = {
        {DOWN,  { 0,  1,  2,  3,  4,  5}},
        {UP,    { 6,  7,  8,  9, 10, 11}},
        {LEFT,  {18, 19, 20, 21, 22, 23}},
        {RIGHT, {12, 13, 14, 15, 16, 17}}
    };

    mGameState.playerSpawn = { mOrigin.x - 600.0f, mOrigin.y + 40.0f };

    mGameState.player = new Entity(
        mGameState.playerSpawn,
        {120.0f, 120.0f},
        "assets/game/player.png",
        ATLAS,
        {4, 6},
        playerAnimationAtlas,
        PLAYER
    );

    mGameState.player->setJumpingPower(600.0f);
    mGameState.player->setColliderDimensions({40.0f, 70.0f});
    mGameState.player->setColliderOffset({-18.0f, 0.0f});
    mGameState.player->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});

    mGameState.coinCounter = 3;
    mGameState.coins = new Entity[mGameState.coinCounter];

    mGameState.coins[0].setTexture("assets/game/coin.png");
    mGameState.coins[0].setEntityType(NPC);
    mGameState.coins[0].setScale({80.0f, 80.0f});
    mGameState.coins[0].setColliderDimensions({50.0f, 50.0f});
    mGameState.coins[0].setPosition({
        mGameState.playerSpawn.x + 110.0f,
        260.0f
    });

    mGameState.coins[1].setTexture("assets/game/coin.png");
    mGameState.coins[1].setEntityType(NPC);
    mGameState.coins[1].setScale({80.0f, 80.0f});
    mGameState.coins[1].setColliderDimensions({50.0f, 50.0f});
    mGameState.coins[1].setPosition({
        mGameState.playerSpawn.x + 555.0f,
        260.0f
    });

    mGameState.coins[2].setTexture("assets/game/coin.png");
    mGameState.coins[2].setEntityType(NPC);
    mGameState.coins[2].setScale({80.0f, 80.0f});
    mGameState.coins[2].setColliderDimensions({50.0f, 50.0f});
    mGameState.coins[2].setPosition({
        mGameState.playerSpawn.x + 1000.0f,
        260.0f
    });

    mGameState.checkpoint = new Entity(
        {mGameState.playerSpawn.x + 1200.0f, 380.5f},
        {75.0f, 95.0f},
        "assets/game/checkpoint.png",
        NPC
    );
    mGameState.checkpoint->setColliderDimensions({35.0f, 70.0f});

    mGameState.enemyCounter = 1;
    mGameState.enemies = new Entity[mGameState.enemyCounter];

    std::map<Direction, std::vector<int>> enemyAnimationAtlas = {
        {LEFT,  { 4, 5, 6, 7 }},
        {RIGHT, { 8, 9, 10, 11 }}
    };

    mGameState.enemies[0].setTexture("assets/game/ai3.png");
    mGameState.enemies[0].setTextureType(ATLAS);
    mGameState.enemies[0].setEntityType(NPC);
    mGameState.enemies[0].setScale({90.0f, 90.0f});
    mGameState.enemies[0].setColliderDimensions({35.0f, 60.0f});
    mGameState.enemies[0].setPosition({
        mGameState.playerSpawn.x + 720.0f,
        320.0f
    });
    mGameState.enemies[0].setSpriteSheetDimensions({4, 4});
    mGameState.enemies[0].setFrameSpeed(8);
    mGameState.enemies[0].setAnimationAtlas(enemyAnimationAtlas);
    mGameState.enemies[0].setDirection(LEFT);
    mGameState.enemies[0].setAIType(LERPER);
    mGameState.enemies[0].setAIState(IDLE);
}

void LevelC::update(float deltaTime)
{
    mGameState.player->update(
        deltaTime,
        nullptr,
        mGameState.map,
        nullptr,
        0
    );

    for (int i = 0; i < mGameState.enemyCounter; i++)
    {
        mGameState.enemies[i].update(
            deltaTime,
            mGameState.player,
            mGameState.map,
            nullptr,
            0
        );
    }

    for (int i = 0; i < mGameState.coinCounter; i++)
    {
        if (mGameState.coins[i].isActive() &&
            mGameState.player->checkCollision(&mGameState.coins[i]))
        {
            mGameState.coins[i].deactivate();
            gCoinsCollected++;
            PlaySound(mGameState.coinSound);
        }
    }

    for (int i = 0; i < mGameState.enemyCounter; i++)
    {
        if (mGameState.enemies[i].isActive() &&
            mGameState.player->checkCollision(&mGameState.enemies[i]))
        {
            gLives--;
            PlaySound(mGameState.hitSound);
            mGameState.player->setPosition(mGameState.playerSpawn);
            mGameState.player->setMovement({0.0f, 0.0f});

            if (gLives <= 0)
            {
                mGameState.nextSceneID = LOSE;
            }
            return;
        }
    }

    bool allCoinsCollected = true;
    for (int i = 0; i < mGameState.coinCounter; i++)
    {
        if (mGameState.coins[i].isActive())
        {
            allCoinsCollected = false;
            break;
        }
    }

    if (mGameState.player->checkCollision(mGameState.checkpoint) &&
        allCoinsCollected && gCoinsCollected == 6)
    {
        PlaySound(mGameState.checkpointSound);
        mGameState.nextSceneID = WIN;
    }

    if (mGameState.player->getPosition().y > END_GAME_THRESHOLD)
    {
        gLives--;
        mGameState.player->setPosition(mGameState.playerSpawn);
        mGameState.player->setMovement({0.0f, 0.0f});

        if (gLives <= 0)
        {
            mGameState.nextSceneID = LOSE;
        }
    }
}

void LevelC::render()
{
    mGameState.map->render();

    for (int i = 0; i < mGameState.coinCounter; i++)
    {
        mGameState.coins[i].render();
    }

    for (int i = 0; i < mGameState.enemyCounter; i++)
    {
        mGameState.enemies[i].render();
    }

    mGameState.checkpoint->render();
    mGameState.player->render();
}

void LevelC::shutdown()
{
    UnloadSound(mGameState.coinSound);
    UnloadSound(mGameState.hitSound);
    UnloadSound(mGameState.checkpointSound);
    
    delete mGameState.player;
    delete[] mGameState.coins;
    delete[] mGameState.enemies;
    delete mGameState.checkpoint;
    delete mGameState.map;

    mGameState.player = nullptr;
    mGameState.coins = nullptr;
    mGameState.enemies = nullptr;
    mGameState.checkpoint = nullptr;
    mGameState.map = nullptr;
}