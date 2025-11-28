#pragma once
#include "IScene.h"
#include <Novice.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define _USE_MATH_DEFINES
#include <math.h>

class StageScene : public IScene {

public:
	void Initialize() override;
	void Update(char* keys, char* preKeys) override;
	void Draw() override;

private:
    typedef struct Vector2 {
        float x;
        float y;
    } Vector2;

    typedef struct Player {
        Vector2 pos;
        float width;
        float height;
        float speed;
        float radius;
        int bulletReloadTime;
        int hp;
        int alive;
    } Player;

    typedef struct Bullet {
        Vector2 pos;
        float width;
        float height;
        float radius;
        float speed;
        int isShoot;
    } Bullet;

    typedef struct Target {
        Vector2 pos;
        float width;
        float height;
        float radius;
        float speed;
        int isAlive;
        int respawnTimer;
        int bulletReloadTime;
        float sqrtfPosX;
        float sqrtfPosY;
        float distanceFromEachOther;
    } Target;

    typedef struct TargetBullet {
        Vector2 pos;
        float width;
        float height;
        float radius;
        float speed;
        int isShoot;
    } TargetBullet;

    typedef struct Boss {
        Vector2 pos;
        float width;
        float height;
        float speed;
        int isAlive;
        int bossTime;
        int hp;
        int bulletReloadTime;
    } Boss;

    typedef struct BossBullet {
        Vector2 pos;
        float width;
        float height;
        float radius;
        float speed;
        int isShoot;
    } BossBullet;

    typedef struct Recovery {
        Vector2 pos;
        float width;
        float height;
        float radius;
        float speed;
        int isAlive;
        int respawnTimer;
        float sqrtfPosX;
        float sqrtfPosY;
        float distanceFromEachOther;
    } Recovery;

    float theta = 0.0f;

    enum playerDirection {
        RIGHTLEFT,
        FRONTBACK,
    };
    playerDirection direction = RIGHTLEFT;

    int ghostRun[5] = {
        Novice::LoadTexture("./Resources/images/ghostRun1.png"),

        Novice::LoadTexture("./Resources/images/ghostRun2.png"),

        Novice::LoadTexture("./Resources/images/ghostRun3.png"),

        Novice::LoadTexture("./Resources/images/ghostRun4.png"),

        Novice::LoadTexture("./Resources/images/ghostRun5.png")
    };

    int ghost[5] = {
        Novice::LoadTexture("./Resources/images/ghost1.png"),

        Novice::LoadTexture("./Resources/images/ghost2.png"),

        Novice::LoadTexture("./Resources/images/ghost3.png"),

        Novice::LoadTexture("./Resources/images/ghost4.png"),

        Novice::LoadTexture("./Resources/images/ghost5.png")
    };

    int mobu[4] = {
        Novice::LoadTexture("./Resources/images/mobu1.png"),

        Novice::LoadTexture("./Resources/images/mobu2.png"),

        Novice::LoadTexture("./Resources/images/mobu3.png"),

        Novice::LoadTexture("./Resources/images/mobu4.png")
    };

    int anko[4] = {
        Novice::LoadTexture("./Resources/images/boss1.png"),

        Novice::LoadTexture("./Resources/images/boss2.png"),

        Novice::LoadTexture("./Resources/images/boss3.png"),

        Novice::LoadTexture("./Resources/images/boss4.png")
    };

    int killScene[4] = {
        Novice::LoadTexture("./Resources/images/gekiha1.png"),

        Novice::LoadTexture("./Resources/images/gekiha2.png"),

        Novice::LoadTexture("./Resources/images/gekiha3.png"),

        Novice::LoadTexture("./Resources/images/gekiha4.png")
    };

    int endScore[10] = {
        Novice::LoadTexture("./Resources/images/number0.png"),

        Novice::LoadTexture("./Resources/images/number1.png"),

        Novice::LoadTexture("./Resources/images/number2.png"),

        Novice::LoadTexture("./Resources/images/number3.png"),

        Novice::LoadTexture("./Resources/images/number4.png"),

        Novice::LoadTexture("./Resources/images/number5.png"),

        Novice::LoadTexture("./Resources/images/number6.png"),

        Novice::LoadTexture("./Resources/images/number7.png"),

        Novice::LoadTexture("./Resources/images/number8.png"),

        Novice::LoadTexture("./Resources/images/number9.png")
    };

    int graphHandleTitol = Novice::LoadTexture("./Resources/images/GAMETITOL.png");

    int graphHandleWin = Novice::LoadTexture("./Resources/images/win.png");

    int graphHandleLose = Novice::LoadTexture("./Resources/images/lose.png");

    int graphHandleRecovery = Novice::LoadTexture("./Resources/images/kaifuku0.png");

    int graphHandleBullet = Novice::LoadTexture("./Resources/images/bullet1.png");

    int graphHandleFire = Novice::LoadTexture("./Resources/images/fire0.png");

    int graphHandleDonut = Novice::LoadTexture("./Resources/images/tekitama1.png");

    int graphHandleHako = Novice::LoadTexture("./Resources/images/hako.png");

    int graphHandleHp = Novice::LoadTexture("./Resources/images/heart.png");

    int graphHandleP = Novice::LoadTexture("./Resources/images/point1.png");

    int graphHandleT = Novice::LoadTexture("./Resources/images/point2.png");

    int graphHandleGame = Novice::LoadTexture("./Resources/images/ohaka.png");

    int frameCount = 0;
    int mobuFrameCount = 0;
    int ankoFrameCount = 0;
    int killSceneFrameCount = 0;

    float firstHalfOhakaScenePosX = 0.0f;
    float firstHalfOhakaScenePosY = 0.0f;
    float firstHalfOhakaSceneSpeed = 1.0f;

    float letterHalfOhakaScenePosX = 1280.0f;
    float letterHalfOhakaScenePosY = 0.0f;
    float letterHalfOhakaSceneSpeed = 1.0f;

    int opBgHandleHome = Novice::LoadAudio("./Resources/sounds/maou_bgm_cyber45.mp3");

    int opBgHandleGame = Novice::LoadAudio("./Resources/sounds/maou_bgm_ethnic33.mp3");

    int opBgHandleBoss = Novice::LoadAudio("./Resources/sounds/maou_bgm_neorock80.mp3");

    int opBgHandleDie = Novice::LoadAudio("./Resources/sounds/maou_bgm_healing14.mp3");

    int opBgHandleHappy = Novice::LoadAudio("./Resources/sounds/maou_bgm_healing13.mp3");

    int homePlayHandle = -1;
    int gamePlayHandle = -1;
    int bossPlayHandle = -1;
    int diePlayHandle = -1;
    int happyPlayHandle = -1;

    enum Scene {
        HOME_SCENE,
        GAME_SCENE,
        WIN_SCENE,
        LOSE_SCENE
    };
    Scene scene = HOME_SCENE;

    int score = 0;
    int textNumber = score;
    int numberArray[5] = {};

    float suujiPosX = 500.0f;
    float suujiPosY = 450.0f;

    int timeUp = 3000;
};