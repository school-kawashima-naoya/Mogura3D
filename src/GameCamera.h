#pragma once
#include "DxLib.h"

// プレイヤーの斜め後ろ上から、少し遅れて追いかけるカメラ
class GameCamera
{
public:
	void Init(VECTOR target);
	void Update(float deltaTime, VECTOR target);
	void Apply() const;

private:
	VECTOR target_ = VGet(0.0f, 0.0f, 0.0f);
};
