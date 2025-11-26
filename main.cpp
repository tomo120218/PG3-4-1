#include "Novice.h"
#include "GameManager.h"

const char kWindowTitle[] = "LE2*_**_***_***";

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	Novice::Initialize(kWindowTitle, 1280, 720);

	GameManager* gameManager = new GameManager();

	// 実行
	gameManager->Run();

	// 解放
	delete gameManager;

	Novice::Finalize();

	return 0;
}
