#include "StageScene.h"
#include "Novice.h"

void StageScene::Initialize() {}

void StageScene::Update(char* keys, char* preKeys) {

	if (preKeys[DIK_SPACE] == 0 && keys[DIK_SPACE] != 0) {
		sceneNo = CLEAR;
	}

    //---------------------------------------------------------------------
    // 変数の初期化と宣言
    //---------------------------------------------------------------------
    // playerの変数
    Player player;
    player.pos.x = 100.0f;
    player.pos.y = 100.0f;
    player.width = 50.0f;
    player.height = 50.0f;
    player.radius = 25.0f;
    player.speed = 5.0f;
    player.bulletReloadTime = 10;
    player.hp = 5;
    player.alive = true;

    // playerのbulletの変数
    Bullet bullet[32];
    for (int j = 0; j < 32; j++) {
        bullet[j].pos.x = -128.0f;
        bullet[j].pos.y = -128.0f;
        bullet[j].width = 24.0f;
        bullet[j].height = 24.0f;
        bullet[j].radius = 12.0f;
        bullet[j].speed = 10.0f;
        bullet[j].isShoot = false;
    }

    // targetの変数
    Target target[20];
    for (int i = 0; i < 20; i++) {
        target[i].pos.x = 1300.0f + i;
        target[i].pos.y = static_cast<float>(rand() % 720);
        target[i].width = 40.0f;
        target[i].height = 40.0f;
        target[i].radius = 20.0f;
        target[i].speed = static_cast<float>(rand() % 15);
        target[i].isAlive = true;
        target[i].respawnTimer = 120;
        target[i].bulletReloadTime = 60;
    }

    // targetのbulletの変数
    TargetBullet targetbullet[32];
    for (int k = 0; k < 32; k++) {
        targetbullet[k].pos.x = -128.0f;
        targetbullet[k].pos.y = -128.0f;
        targetbullet[k].width = 8.0f;
        targetbullet[k].height = 16.0f;
        targetbullet[k].radius = 8.0f;
        targetbullet[k].speed = 0.5f;
        targetbullet[k].isShoot = false;
    }

    // bossの変数
    Boss boss;
    boss.pos.x = 1400.0f;
    boss.pos.y = 300.0f;
    boss.width = 100.0f;
    boss.height = 100.0f;
    boss.speed = 5.0f;
    boss.hp = 25;
    boss.bulletReloadTime = 10;
    boss.isAlive = true;

    // bossのbulletの変数
    BossBullet bossbullet[32];
    for (int l = 0; l < 32; l++) {
        bossbullet[l].pos.x = -128.0f;
        bossbullet[l].pos.y = -128.0f;
        bossbullet[l].width = 40.0f;
        bossbullet[l].height = 40.0f;
        bossbullet[l].radius = 20.0f;
        bossbullet[l].speed = 20.0f;
        bossbullet[l].isShoot = false;
    }

    // recoveryの変数
    Recovery recovery;
    recovery.pos.x = 200.0f;
    recovery.pos.y = 50.0f;
    recovery.width = 32.0f;
    recovery.height = 32.0f;
    recovery.radius = 16.0f;
    recovery.speed = 7.0f;
    recovery.isAlive = true;
    recovery.respawnTimer = 500;

    // 更新処理
    if (player.hp <= 0) {

        scene = LOSE_SCENE;
    }

    if (boss.hp <= 0) {

        scene = WIN_SCENE;

        textNumber = score;

        // 万から一までの桁の指定と余り
        if (score >= 1000) {
            numberArray[0] = textNumber / 1000;
            textNumber %= 1000;
        }

        if (score >= 100) {

            numberArray[1] = textNumber / 100;
            textNumber %= 100;
        }
    }

    // gameの音源再生
    if (!Novice::IsPlayingAudio(gamePlayHandle) || gamePlayHandle == -1) {
        gamePlayHandle = Novice::PlayAudio(opBgHandleGame, true, 1.0f);
    }

    // homeの音源停止
    Novice::StopAudio(homePlayHandle);

    //ohakaの背景の移動
    firstHalfOhakaScenePosX -= firstHalfOhakaSceneSpeed;
    letterHalfOhakaScenePosX -= letterHalfOhakaSceneSpeed;

    //背景が画面外に出たとき
    if (firstHalfOhakaScenePosX <= -1280) {
        firstHalfOhakaScenePosX = 1280;
    }

    if (letterHalfOhakaScenePosX <= -1280) {
        letterHalfOhakaScenePosX = 1280;
    }

    // 描画処理
    Novice::DrawSprite(static_cast<int>(letterHalfOhakaScenePosX), static_cast<int>(letterHalfOhakaScenePosY), graphHandleGame, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
    Novice::DrawSprite(static_cast<int>(firstHalfOhakaScenePosX), static_cast<int>(firstHalfOhakaScenePosY), graphHandleGame, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);

    //---------------------------------------------------------------------
    // playerの処理
    //---------------------------------------------------------------------
    // 更新処理

    // 上方向へ移動
    if (Novice::CheckHitKey(DIK_W)) {
        player.pos.y -= player.speed;
        direction = RIGHTLEFT;

        // 上の上限
        if (player.pos.y <= 0.0f) {
            player.pos.y = 0.0f;
        }
    }

    // 左方向へ移動
    if (Novice::CheckHitKey(DIK_A)) {
        player.pos.x -= player.speed;
        direction = FRONTBACK;

        // 左の上限
        if (player.pos.x <= 0.0f) {
            player.pos.x = 0.0f;
        }
    }

    // 右方向への移動
    if (Novice::CheckHitKey(DIK_D)) {
        player.pos.x += player.speed;
        direction = FRONTBACK;

        // 右の上限
        if (player.pos.x >= 1250.0f) {
            player.pos.x = 1250.0f;
        }
    }

    // 下方向への移動
    if (Novice::CheckHitKey(DIK_S)) {
        player.pos.y += player.speed;
        direction = RIGHTLEFT;

        // 下の上限
        if (player.pos.y >= 690.0f) {
            player.pos.y = 690.0f;
        }
    }

    // frameCountの処理
    frameCount += 1;
    if (frameCount >= 60) {
        frameCount = 0;
    }

    // 描画処理
    if (player.alive) {
        switch (direction) {
        case RIGHTLEFT:
            Novice::DrawSprite(static_cast<int>(player.pos.x - 30), static_cast<int>(player.pos.y - 25),
                ghost[frameCount / 12], 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
            break;
        case FRONTBACK:
            Novice::DrawSprite(static_cast<int>(player.pos.x - 30), static_cast<int>(player.pos.y - 25),
                ghostRun[frameCount / 12], 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
            break;
        }
    }

    //-------------------------------------------------------------------
    // bulletの処理
    //-------------------------------------------------------------------
    // 更新処理

    // SPACEキーを押した時の処理
    if (keys[DIK_SPACE]) {

        // playerから撃たれた後のリロード
        if (player.bulletReloadTime > 0) {
            player.bulletReloadTime -= 1;
        } else {
            player.bulletReloadTime = 10;
        }

        // リロードされていたら撃つ
        if (player.bulletReloadTime <= 0) {
            for (int j = 0; j < 32; j++) {
                if (!bullet[j].isShoot) {
                    bullet[j].isShoot = true;
                    bullet[j].pos.x = player.pos.x;
                    bullet[j].pos.y = player.pos.y;
                    break;
                }
            }
        }
    }

    // 撃たれた弾の移動
    for (int j = 0; j < 32; j++) {
        if (bullet[j].isShoot) {

            // 左方向に進ませる
            bullet[j].pos.x += bullet[j].speed;

            // 画面外に出たら発射フラグをFalseに変更する
            if (bullet[j].pos.x >= 1280 - bullet[j].height / 2.0f) {
                bullet[j].isShoot = false;
            }
        }
    }

    // 描画処理
    for (int j = 0; j < 32; j++) {
        if (bullet[j].isShoot) {
            Novice::DrawSprite(static_cast<int>(bullet[j].pos.x + 15),
                static_cast<int>(bullet[j].pos.y - 20), graphHandleBullet,
                1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }
    }

    //---------------------------------------------------------------------
    // targetの処理
    //---------------------------------------------------------------------
    // 更新処理

    // targetの移動
    for (int i = 0; i < 20; i++) {
        if (target[i].isAlive) {
            target[i].pos.x -= target[i].speed;

            // targetが画面外にいくと消える
            if (target[i].pos.x <= -100) {
                target[i].isAlive = false;
            }
        }
    }

    // targetのリスポーン
    for (int i = 0; i < 20; i++) {
        if (!target[i].isAlive) {
            target[i].respawnTimer -= 1;
            if (target[i].respawnTimer <= 0) {
                target[i].respawnTimer = 120;
                target[i].isAlive = true;
                target[i].pos.x = 1300.0f + i;
                target[i].pos.y = static_cast<float>(rand() % 720);
            }
        }
    }

    // frameCountの処理
    mobuFrameCount += 1;
    if (mobuFrameCount >= 60) {
        mobuFrameCount = 0;
    }

    killSceneFrameCount += 1;
    if (killSceneFrameCount >= 60) {
        killSceneFrameCount = 0;
    }

    // 描画処理
    for (int i = 0; i < 20; i++) {
        if (target[i].isAlive) {
            Novice::DrawSprite(static_cast<int>(target[i].pos.x), static_cast<int>(target[i].pos.y - 25),
                mobu[frameCount / 15], 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }

        if (!target[i].isAlive) {
            killSceneFrameCount += 1;
            if (killSceneFrameCount >= 60) {
                killSceneFrameCount = 0;
            }

            Novice::DrawSprite(static_cast<int>(target[i].pos.x - 30), static_cast<int>(target[i].pos.y - 50),
                killScene[frameCount / 15], 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }
    }

    //---------------------------------------------------------------------
    // targetbulletの処理
    //---------------------------------------------------------------------
    // 更新処理

    // targetから撃たれた後のリロード
    for (int i = 0; i < 20; i++) {
        if (target[i].isAlive) {
            if (target[i].bulletReloadTime > 0) {
                target[i].bulletReloadTime -= 1;
            } else {
                target[i].bulletReloadTime = 60;
            }
        }

        // リロードされていたら撃つ
        if (target[i].bulletReloadTime <= 0) {
            for (int k = 0; k < 32; k++) {
                if (!targetbullet[k].isShoot) {
                    targetbullet[k].isShoot = true;
                    targetbullet[k].pos.x = target[i].pos.x;
                    targetbullet[k].pos.y = target[i].pos.y;
                    target[i].bulletReloadTime = 60;
                    break;
                }
            }
        }
    }

    // 撃たれた弾の移動
    for (int i = 0; i < 20; i++) {
        for (int k = 0; k < 32; k++) {
            if (targetbullet[k].isShoot) {

                // 左方向に進ませる
                targetbullet[k].pos.x -= targetbullet[k].speed;

                // 画面外に出たら発射フラグをFalseに変更する
                if (targetbullet[k].pos.x <= 0 + targetbullet[k].height / 2.0f) {
                    targetbullet[k].isShoot = false;
                }
            }
        }
    }

    // 描画処理
    for (int k = 0; k < 32; k++) {
        if (targetbullet[k].isShoot) {
            Novice::DrawSprite(static_cast<int>(targetbullet[k].pos.x - 15),
                static_cast<int>(targetbullet[k].pos.y - 15), graphHandleFire,
                1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }
    }

    //-------------------------------------------------------------------
    // 時間が0になった時boss登場
    //-------------------------------------------------------------------
    timeUp -= 1;
    if (timeUp <= 0) {
        for (int i = 0; i < 20; i++) {
            target[i].isAlive = false;
            for (int j = 0; j < 32; j++) {
                for (int k = 0; k < 32; k++) {
                    targetbullet[k].isShoot = false;
                    recovery.isAlive = false;
                    if (timeUp <= 0) {
                        timeUp = 0;
                    }
                }
            }
        }

        //-------------------------------------------------------------------
        // bossの処理
        //-------------------------------------------------------------------
        // 更新処理

        // frameCountの処理
        ankoFrameCount += 1;
        if (ankoFrameCount >= 60) {
            ankoFrameCount = 0;
        }

        // 時間経過で登場
        boss.pos.x -= boss.speed;
        if (boss.pos.x <= 1100.0f) {
            boss.pos.x = 1100.0f;

            // 上下移動
            boss.pos.y += sinf(theta * 1.0f) * 10.0f;
            theta += float(M_PI) / 30.0f;
        }

        // bossのhpが0になった時
        if (boss.hp <= 0) {
            boss.isAlive = false;
            for (int l = 0; l < 32; l++) {
                bossbullet[l].isShoot = false;
            }
            player.alive = false;
            for (int j = 0; j < 32; j++) {
                bullet[j].isShoot = false;
            }
        }

        // 描画処理
        // HP表示
        Novice::DrawSprite(1080, 10, graphHandleHako, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);

        if (boss.hp >= 20) {
            Novice::DrawSprite(1227, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }

        if (boss.hp >= 15) {
            Novice::DrawSprite(1192, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }

        if (boss.hp >= 10) {
            Novice::DrawSprite(1157, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }

        if (boss.hp >= 5) {
            Novice::DrawSprite(1122, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }

        if (boss.hp >= 1) {
            Novice::DrawSprite(1087, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }

        // boss描画処理
        if (boss.isAlive) {
            Novice::DrawSprite(static_cast<int>(boss.pos.x - 70), static_cast<int>(boss.pos.y - 100),
                anko[frameCount / 15], 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }

        if (!boss.isAlive) {
            killSceneFrameCount += 1;
            if (killSceneFrameCount >= 60) {
                killSceneFrameCount = 0;
            }

            Novice::DrawSprite(static_cast<int>(boss.pos.x), static_cast<int>(boss.pos.y - 25),
                killScene[frameCount / 15], 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
        }

        //-------------------------------------------------------------------
        // bossbulletの処理
        //-------------------------------------------------------------------
        // 更新処理

        // bossから撃たれた後のリロード
        if (boss.isAlive) {
            if (boss.bulletReloadTime > 0) {
                boss.bulletReloadTime -= 1;
            } else {
                boss.bulletReloadTime = 10;
            }
        }

        // リロードされていたら撃つ
        if (boss.bulletReloadTime <= 0) {
            for (int l = 0; l < 32; l++) {
                if (!bossbullet[l].isShoot) {
                    bossbullet[l].isShoot = true;
                    bossbullet[l].pos.x = boss.pos.x;
                    bossbullet[l].pos.y = boss.pos.y;
                    break;
                }
            }
        }

        // 撃たれた弾の移動
        for (int l = 0; l < 32; l++) {
            if (bossbullet[l].isShoot) {

                // 左方向に進ませる
                bossbullet[l].pos.x -= bossbullet[l].speed;

                // 画面外に出たら発射フラグをFalseに変更する
                if (bossbullet[l].pos.x <= 0 + bossbullet[l].height / 2.0f) {
                    bossbullet[l].isShoot = false;
                }
            }
        }

        // 描画処理
        for (int l = 0; l < 32; l++) {
            if (bossbullet[l].isShoot) {
                Novice::DrawSprite(static_cast<int>(bossbullet[l].pos.x + 5),
                    static_cast<int>(bossbullet[l].pos.y - 25), graphHandleDonut,
                    1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
            }
        }

        // bossの音源再生
        if (!Novice::IsPlayingAudio(bossPlayHandle) || bossPlayHandle == -1) {
            bossPlayHandle = Novice::PlayAudio(opBgHandleBoss, true, 1.0f);
        }

        // gameの音源停止
        Novice::StopAudio(gamePlayHandle);
    }

    //---------------------------------------------------------------------
    // recoveryの処理
    //---------------------------------------------------------------------
    // 更新処理

    // recoveryの移動
    if (recovery.isAlive) {
        recovery.pos.y += recovery.speed;

        // recoveryが画面外にいくと消える
        if (recovery.pos.y >= 800) {
            recovery.isAlive = false;
        }
    }

    // recoveryのリスポーン
    if (!recovery.isAlive) {
        recovery.respawnTimer -= 1;
        if (recovery.respawnTimer <= 0) {
            recovery.respawnTimer = 500;
            recovery.isAlive = true;
            recovery.pos.x = 200.0f;
            recovery.pos.y = -50.0f;
        }
    }

    // 描画処理
    if (recovery.isAlive) {
        Novice::DrawSprite(static_cast<int>(recovery.pos.x - 35),
            static_cast<int>(recovery.pos.y - 30), graphHandleRecovery,
            1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
    }

    //-------------------------------------------------------------------
    // 当たり判定
    //-------------------------------------------------------------------

    // targetからbulletの当たり判定
    for (int i = 0; i < 20; i++) {
        if (target[i].isAlive) {
            for (int j = 0; j < 32; j++) {
                if (bullet[j].isShoot) {
                    if (target[i].radius + bullet[j].radius >= sqrtf(static_cast<float>(
                        pow(target[i].pos.x - bullet[j].pos.x, 2) + pow(target[i].pos.y - bullet[j].pos.y, 2)))) {
                        target[i].isAlive = false;
                        bullet[j].isShoot = false;
                        score += 100;
                    }
                }
            }
        }
    }

    // playerからtargetの当たり判定
    for (int i = 0; i < 20; i++) {
        if (target[i].isAlive) {
            if (player.alive) {
                if (target[i].radius + (player.width / 2) >= sqrtf(static_cast<float>(
                    pow(target[i].pos.x - player.pos.x, 2) + pow(target[i].pos.y - player.pos.y, 2)))) {
                    target[i].isAlive = false;
                    player.hp -= 1;
                }
            }
        }
    }

    // bulletからtargetbulletの当たり判定
    for (int j = 0; j < 32; j++) {
        if (bullet[j].isShoot) {
            for (int k = 0; k < 32; k++) {
                if (targetbullet[k].isShoot) {
                    if (targetbullet[k].radius + bullet[j].radius >= sqrtf(static_cast<float>(
                        pow(targetbullet[k].pos.x - bullet[j].pos.x, 2) + pow(targetbullet[k].pos.y - bullet[j].pos.y, 2)))) {
                        targetbullet[k].isShoot = false;
                        bullet[j].isShoot = false;
                    }
                }
            }
        }
    }

    // targetbulletからplayerの当たり判定
    if (player.alive) {
        for (int k = 0; k < 32; k++) {
            if (targetbullet[k].isShoot) {
                if (player.radius + targetbullet[k].radius >= sqrtf(static_cast<float>(
                    pow(player.pos.x - targetbullet[k].pos.x, 2) + pow(player.pos.y - targetbullet[k].pos.y, 2)))) {
                    targetbullet[k].isShoot = false;
                    player.hp -= 1;
                }
            }
        }
    }

    // recoveryからplayerの当たり判定
    if (recovery.isAlive) {
        if (player.alive) {
            if (recovery.radius + (player.width / 2) >= sqrtf(static_cast<float>(
                pow(recovery.pos.x - player.pos.x, 2) + pow(recovery.pos.y - player.pos.y, 2)))) {
                recovery.isAlive = false;
                player.hp += 3;
                if (player.hp >= 6) {
                    player.hp = 5;
                }
            }
        }
    }

    // bossbulletからbulletの当たり判定
    for (int l = 0; l < 32; l++) {
        if (bossbullet[l].isShoot) {
            for (int j = 0; j < 32; j++) {
                if (bullet[j].isShoot) {
                    if (bullet[j].radius + bossbullet[l].radius >= sqrtf(static_cast<float>(
                        pow(bullet[j].pos.x - bossbullet[l].pos.x, 2) + pow(bullet[j].pos.y - bossbullet[l].pos.y, 2)))) {
                        bossbullet[l].isShoot = false;
                        bullet[j].isShoot = false;
                    }
                }
            }
        }
    }

    // bossbulletからplayerの当たり判定
    for (int l = 0; l < 32; l++) {
        if (bossbullet[l].isShoot) {
            if (player.alive) {
                if (player.width / 2 + bossbullet[l].radius >= sqrtf(static_cast<float>(
                    pow(player.pos.x - bossbullet[l].pos.x, 2) + pow(player.pos.y - bossbullet[l].pos.y, 2)))) {
                    bossbullet[l].isShoot = false;
                    player.hp -= 1;
                }
            }
        }
    }

    // bossからbulletの当たり判定
    if (boss.isAlive) {
        for (int j = 0; j < 32; j++) {
            if (bullet[j].isShoot) {
                if (boss.width / 2 + bullet[j].radius >= sqrtf(static_cast<float>(
                    pow(boss.pos.x - bullet[j].pos.x, 2) + pow(boss.pos.y - bullet[j].pos.y, 2)))) {
                    bullet[j].isShoot = false;
                    boss.hp -= 1;
                }
            }
        }
    }

    //-------------------------------------------------------------------
    // もしHPが0になった時
    //-------------------------------------------------------------------
    if (player.hp == 0) {
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 32; j++) {
                for (int k = 0; k < 32; k++) {
                    for (int l = 0; l < 32; l++) {
                        player.alive = false;
                        target[i].isAlive = false;
                        bullet[j].isShoot = false;
                        targetbullet[k].isShoot = false;
                        boss.isAlive = false;
                        bossbullet[l].isShoot = false;
                        recovery.isAlive = false;
                        timeUp = 3;
                        if (timeUp <= 3) {
                            timeUp = 3;
                        }
                    }
                }
            }
        }
    }

    // scoreの最大
    if (score >= 10000) {
        score = 9999;
    }

    // 描画処理
    Novice::DrawSprite(10, 10, graphHandleHako, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);

    // HP表示
    if (player.hp >= 5) {
        Novice::DrawSprite(157, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
    }

    if (player.hp >= 4) {
        Novice::DrawSprite(122, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
    }

    if (player.hp >= 3) {
        Novice::DrawSprite(87, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
    }

    if (player.hp >= 2) {
        Novice::DrawSprite(52, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
    }

    if (player.hp >= 1) {
        Novice::DrawSprite(17, 25, graphHandleHp, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
    }
}

void StageScene::Draw() {
	Novice::ScreenPrintf(0, 0, "Current Scene : Stage");
	Novice::ScreenPrintf(0, 30, "Push Space : Next Scene");
}