#pragma once

// キーボードの押した瞬間を判定するための入力クラス
class Input
{
public:
	void Update();

	bool IsDown(int keyCode) const;
	bool IsTrigger(int keyCode) const;

private:
	char now_[256] = {};
	char prev_[256] = {};
};
