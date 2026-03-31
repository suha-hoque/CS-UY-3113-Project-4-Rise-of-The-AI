/**
* Author: Suha Hoque
* Assignment: Rise of the AI
* Date due: 2026-04-04, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Lose.h"
#include "Scene.h"

extern int gLives;
extern int gCoinsCollected;

Lose::Lose() : Scene{{0.0f}, "#000000"} {}

Lose::Lose(Vector2 origin, const char *bgHexCode) : Scene{origin, bgHexCode} {}

Lose::~Lose() { shutdown(); }

void Lose::initialise()
{
    mGameState.nextSceneID = -1;
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.coinCounter = 0;
    mGameState.enemies = nullptr;
    mGameState.enemyCounter = 0;
    mGameState.checkpoint = nullptr;
}

void Lose::update(float deltaTime)
{
    (void) deltaTime;
}

void Lose::render()
{
    DrawText("YOU LOSE!", (int)mOrigin.x - 135, (int)mOrigin.y - 40, 55, WHITE);
    DrawText("No lives remaining", (int)mOrigin.x - 130, (int)mOrigin.y + 20, 28, WHITE);
    DrawText("Press ENTER to return to menu", (int)mOrigin.x - 210, (int)mOrigin.y + 70, 26, YELLOW);
}

void Lose::shutdown()
{
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.enemies = nullptr;
    mGameState.checkpoint = nullptr;
}