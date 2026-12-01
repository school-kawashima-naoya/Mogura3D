#include "Input.h"
#include <cstring>
#include "DxLib.h"

void Input::Update()
{
	std::memcpy(prev_, now_, sizeof(now_));
	GetHitKeyStateAll(now_);
}

bool Input::IsDown(int keyCode) const
{
	return now_[keyCode] != 0;
}

bool Input::IsTrigger(int keyCode) const
{
	return now_[keyCode] != 0 && prev_[keyCode] == 0;
}
