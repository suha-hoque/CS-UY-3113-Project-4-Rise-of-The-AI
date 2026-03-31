/**
* Author: Suha Hoque
* Assignment: Rise of the AI
* Date due: 2026-04-04, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/Entity.h"
#include "CS3113/Scene.h"
#include "CS3113/cs3113.h"
#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/Menu.h"
#include "CS3113/Win.h"
#include "CS3113/Lose.h"


constexpr int SCREEN_WIDTH = 1000,
              SCREEN_HEIGHT = 600,
              FPS = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

int gLives = 5;
int gCoinsCollected = 0;
constexpr int TOTAL_COINS = 6;

AppStatus gAppStatus = RUNNING;
float gPreviousTicks = 0.0f,
      gTimeAccumulator = 0.0f;

Camera2D gCamera = { 0 };

Scene *gCurrentScene = nullptr;
std::vector<Scene*> gLevels = {};

Menu *gMenu = nullptr;
LevelA *gLevelA = nullptr;
LevelB *gLevelB = nullptr;
LevelC *gLevelC = nullptr;
Win *gWin = nullptr;
Lose *gLose = nullptr;

Music gBGM;


void switchScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();


void switchScene(Scene *scene)
{
    gCurrentScene = scene;
    gCurrentScene->initialise();

    if (gCurrentScene->getState().player != nullptr)
        gCamera.target = gCurrentScene->getState().player->getPosition();
    else
        gCamera.target = ORIGIN;
}


void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Rise of the AI");
    InitAudioDevice();
    gBGM = LoadMusicStream("assets/audio/bgm.wav");
    PlayMusicStream(gBGM);
    SetMusicVolume(gBGM, 0.5f);

    gMenu = new Menu(ORIGIN, "#000000");
    gLevelA = new LevelA(ORIGIN, "#87CEEB");
    gLevelB = new LevelB(ORIGIN, "#87CEEB");
    gLevelC = new LevelC(ORIGIN, "#87CEEB");
    gWin = new Win(ORIGIN, "#00FF00");
    gLose = new Lose(ORIGIN, "#FF0000");

    gLevels.push_back(gMenu);
    gLevels.push_back(gLevelA);
    gLevels.push_back(gLevelB);
    gLevels.push_back(gLevelC);
    gLevels.push_back(gWin);
    gLevels.push_back(gLose);

    switchScene(gLevels[MENU]);

    gCamera.offset = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom = 1.0f;

    SetTargetFPS(FPS);
}


void processInput()
{
    if (gCurrentScene == gLevels[LEVEL_A] ||
        gCurrentScene == gLevels[LEVEL_B] ||
        gCurrentScene == gLevels[LEVEL_C])
    {
        gCurrentScene->getState().player->resetMovement();

        if (IsKeyDown(KEY_A)) gCurrentScene->getState().player->moveLeft();
        else if (IsKeyDown(KEY_D)) gCurrentScene->getState().player->moveRight();

        if (IsKeyPressed(KEY_W) &&
            gCurrentScene->getState().player->isCollidingBottom())
        {
            gCurrentScene->getState().player->jump();
        }

        if (GetLength(gCurrentScene->getState().player->getMovement()) > 1.0f)
            gCurrentScene->getState().player->normaliseMovement();
    }

    if (gCurrentScene == gLevels[MENU] && IsKeyPressed(KEY_ENTER))
    {
        switchScene(gLevels[LEVEL_A]);
    }

    if (gCurrentScene == gLevels[WIN] && IsKeyPressed(KEY_ENTER))
    {
        gLives = 5;
        gCoinsCollected = 0;
        switchScene(gLevels[MENU]);
    }

    if (gCurrentScene == gLevels[LOSE] && IsKeyPressed(KEY_ENTER))
    {
        gLives = 5;
        gCoinsCollected = 0;
        switchScene(gLevels[MENU]);
    }

    if (IsKeyPressed(KEY_ONE)) switchScene(gLevels[LEVEL_A]);
    if (IsKeyPressed(KEY_TWO)) switchScene(gLevels[LEVEL_B]);
    if (IsKeyPressed(KEY_THREE)) switchScene(gLevels[LEVEL_C]);

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update()
{
    UpdateMusicStream(gBGM);

    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;
    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        if (gCurrentScene->getState().player != nullptr)
            {
                Vector2 currentPlayerPosition = {
                    gCurrentScene->getState().player->getPosition().x,
                    ORIGIN.y
                };
                panCamera(&gCamera, &currentPlayerPosition);
            }
    }

    if (gCurrentScene->getState().nextSceneID != -1)
    {
        int id = gCurrentScene->getState().nextSceneID;
        switchScene(gLevels[id]);
    }
}

void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(gCurrentScene->getBGColourHexCode()));

    BeginMode2D(gCamera);
    gCurrentScene->render();
    EndMode2D();

    if (gCurrentScene == gLevels[LEVEL_A] ||
        gCurrentScene == gLevels[LEVEL_B] ||
        gCurrentScene == gLevels[LEVEL_C])
    {
        DrawText(TextFormat("Lives: %d", gLives), 20, 20, 28, WHITE);
        DrawText(TextFormat("Coins: %d/%d", gCoinsCollected, TOTAL_COINS), 20, 55, 28, YELLOW);
    }

    EndDrawing();
}

void shutdown()
{
    delete gMenu;
    delete gLevelA;
    delete gLevelB;
    delete gLevelC;
    delete gWin;
    delete gLose;

    for (int i = 0; i < (int) gLevels.size(); i++) gLevels[i] = nullptr;
    gLevels.clear();

    StopMusicStream(gBGM);
    UnloadMusicStream(gBGM);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();
    return 0;
}