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
#include "Menu.h"

extern int gLives;
extern int gCoinsCollected;

Menu::Menu() : Scene{{0.0f}, "#000000"} {}

Menu::Menu(Vector2 origin, const char *bgHexCode) : Scene{origin, bgHexCode} {}

Menu::~Menu() { shutdown(); }

void Menu::initialise()
{
    mGameState.nextSceneID = -1;
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.coinCounter = 0;
    mGameState.enemies = nullptr;
    mGameState.enemyCounter = 0;
    mGameState.checkpoint = nullptr;

    gLives = 5; // reset lives at the start of the game
    gCoinsCollected = 0;
}

void Menu::update(float deltaTime)
{
    (void) deltaTime;
}

void Menu::render()
{
    DrawText("Rise of the Zombies", (int)mOrigin.x - 235, (int)mOrigin.y - 60, 50, WHITE);
    DrawText("Press ENTER to Start", (int)mOrigin.x - 175, (int)mOrigin.y + 10, 30, YELLOW);
    DrawText("A/D to move, W to jump", (int)mOrigin.x - 165, (int)mOrigin.y + 60, 24, LIGHTGRAY);
}

void Menu::shutdown()
{
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.enemies = nullptr;
    mGameState.checkpoint = nullptr;
}