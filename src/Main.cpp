#include "DxLib.h"
#include "Game.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	SetUseCharCodeFormat(DX_CHARCODEFORMAT_UTF8);
	ChangeWindowMode(TRUE);
	SetGraphMode(Game::SCREEN_WIDTH, Game::SCREEN_HEIGHT, 32);
	SetMainWindowText("3D もぐらたたき");

	if (DxLib_Init() == -1)
	{
		return -1;
	}
	SetDrawScreen(DX_SCREEN_BACK);

	Game game;
	game.Init();

	int prevTime = GetNowCount();
	while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
	{
		const int now = GetNowCount();
		const float deltaTime = (now - prevTime) / 1000.0f;
		prevTime = now;

		game.Update(deltaTime);

		ClearDrawScreen();
		game.Draw();
		ScreenFlip();
	}

	DxLib_End();
	return 0;
}
