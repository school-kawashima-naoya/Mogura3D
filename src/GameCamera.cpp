#include "GameCamera.h"
#include <algorithm>

namespace
{
	const VECTOR OFFSET = VGet(0.0f, 320.0f, -360.0f);
	constexpr float FOLLOW_RATE = 5.0f;
}

void GameCamera::Init(VECTOR target)
{
	target_ = target;
	SetCameraNearFar(10.0f, 3000.0f);
}

void GameCamera::Update(float deltaTime, VECTOR target)
{
	const float t = std::min(1.0f, FOLLOW_RATE * deltaTime);
	target_ = VAdd(target_, VScale(VSub(target, target_), t));
}

void GameCamera::Apply() const
{
	SetCameraPositionAndTarget_UpVecY(VAdd(target_, OFFSET), target_);
}
