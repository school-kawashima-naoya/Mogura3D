#pragma once

// 画面に出す文字 (残り時間・スコア・タイトル・結果) をまとめたクラス
class Hud
{
public:
	void DrawPlaying(float remainingTime, int score, int combo) const;
	void DrawTitle() const;
	void DrawResult(int score, int hitCount, int bestCombo) const;

private:
	void DrawCentered(int y, const char* text, unsigned int color) const;
};
