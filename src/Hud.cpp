#include "Hud.h"
#include <cmath>
#include <cstring>
#include "DxLib.h"
#include "Game.h"

void Hud::DrawPlaying(float remainingTime, int score, int combo) const
{
	SetFontSize(28);
	const unsigned int white = GetColor(255, 255, 255);
	const unsigned int timeColor = remainingTime <= 10.0f ? GetColor(255, 90, 90) : white;
	DrawFormatString(20, 16, timeColor, "残り時間 %d 秒", static_cast<int>(std::ceil(remainingTime)));
	DrawFormatString(20, 52, white, "スコア %d", score);
	if (combo >= 2)
	{
		DrawFormatString(20, 88, GetColor(255, 220, 80), "%d コンボ!", combo);
	}
	SetFontSize(18);
	DrawString(20, Game::SCREEN_HEIGHT - 30, "移動: WASD / 矢印キー   たたく: スペース   終了: Esc", white);
}

void Hud::DrawTitle() const
{
	SetFontSize(56);
	DrawCentered(200, "3D もぐらたたき", GetColor(255, 240, 160));
	SetFontSize(24);
	DrawCentered(300, "制限時間 60 秒。出てきたもぐらをハンマーでたたこう", GetColor(255, 255, 255));
	DrawCentered(340, "時間がたつほど、もぐらは速く・たくさん出てくる", GetColor(255, 255, 255));
	DrawCentered(420, "スペースキーでスタート", GetColor(255, 220, 80));
}

void Hud::DrawResult(int score, int hitCount, int bestCombo) const
{
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 160);
	DrawBox(0, 0, Game::SCREEN_WIDTH, Game::SCREEN_HEIGHT, GetColor(0, 0, 0), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	SetFontSize(56);
	DrawCentered(170, "タイムアップ!", GetColor(255, 240, 160));
	SetFontSize(32);
	char buffer[128];
	snprintf(buffer, sizeof(buffer), "スコア %d", score);
	DrawCentered(270, buffer, GetColor(255, 255, 255));
	snprintf(buffer, sizeof(buffer), "たたいた数 %d 匹   最大コンボ %d", hitCount, bestCombo);
	DrawCentered(320, buffer, GetColor(255, 255, 255));
	SetFontSize(24);
	DrawCentered(420, "スペースキーでタイトルへ", GetColor(255, 220, 80));
}

void Hud::DrawCentered(int y, const char* text, unsigned int color) const
{
	const int width = GetDrawStringWidth(text, static_cast<int>(std::strlen(text)));
	DrawString((Game::SCREEN_WIDTH - width) / 2, y, text, color);
}
