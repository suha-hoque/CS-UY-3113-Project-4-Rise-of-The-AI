/**
* Author: Suha Hoque
* Assignment: Rise of the AI
* Date due: 2026-04-04, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Scene.h"

Scene::Scene() : mOrigin{{}}
{
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.coinCounter = 0;
    mGameState.enemies = nullptr;
    mGameState.enemyCounter = 0;
    mGameState.checkpoint = nullptr;
    mGameState.nextSceneID = -1;

    mGameState.bgm = { 0 };
    mGameState.coinSound = { 0 };
    mGameState.hitSound = { 0 };
    mGameState.checkpointSound = { 0 };
}

Scene::Scene(Vector2 origin, const char *bgHexCode)
    : mOrigin{origin}, mBGColourHexCode{bgHexCode}
{
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.coinCounter = 0;
    mGameState.enemies = nullptr;
    mGameState.enemyCounter = 0;
    mGameState.checkpoint = nullptr;
    mGameState.nextSceneID = -1;

    mGameState.bgm = { 0 };
    mGameState.coinSound = { 0 };
    mGameState.hitSound = { 0 };
    mGameState.checkpointSound = { 0 };
}