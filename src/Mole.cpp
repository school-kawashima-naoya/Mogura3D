#include "Mole.h"
#include <algorithm>

namespace
{
	constexpr float MOVE_SPEED = 4.0f;  // height_ が 1 秒あたりに変わる量
	constexpr float STUN_TIME = 0.4f;
	constexpr float MAX_RISE = 40.0f;   // 完全に出たときの体の中心の高さ
	constexpr float HIDDEN_DEPTH = -30.0f;
}

Mole::Mole(VECTOR holePosition)
	: holePosition_(holePosition)
{
}

void Mole::Update(float deltaTime)
{
	switch (state_)
	{
	case State::Hidden:
		break;
	case State::Rising:
		height_ = std::min(1.0f, height_ + MOVE_SPEED * deltaTime);
		if (height_ >= 1.0f)
		{
			state_ = State::Staying;
		}
		break;
	case State::Staying:
		stayTimer_ -= deltaTime;
		if (stayTimer_ <= 0.0f)
		{
			state_ = State::Sinking;
		}
		break;
	case State::Sinking:
		height_ = std::max(0.0f, height_ - MOVE_SPEED * deltaTime);
		if (height_ <= 0.0f)
		{
			state_ = State::Hidden;
		}
		break;
	case State::Stunned:
		stunTimer_ -= deltaTime;
		if (stunTimer_ <= 0.0f)
		{
			state_ = State::Sinking;
		}
		break;
	}
}

void Mole::Draw() const
{
	if (state_ == State::Hidden)
	{
		return;
	}

	const VECTOR body = BodyCenter();
	const unsigned int bodyColor = state_ == State::Stunned ? GetColor(230, 90, 90) : GetColor(130, 85, 50);
	DrawSphere3D(body, RADIUS, 16, bodyColor, GetColor(0, 0, 0), TRUE);

	// 顔はカメラ側 (-Z) に向ける
	const unsigned int eyeColor = GetColor(20, 20, 20);
	DrawSphere3D(VAdd(body, VGet(-8.0f, 8.0f, -RADIUS + 3.0f)), 3.5f, 8, eyeColor, eyeColor, TRUE);
	DrawSphere3D(VAdd(body, VGet(8.0f, 8.0f, -RADIUS + 3.0f)), 3.5f, 8, eyeColor, eyeColor, TRUE);
	const unsigned int noseColor = GetColor(240, 150, 170);
	DrawSphere3D(VAdd(body, VGet(0.0f, 0.0f, -RADIUS)), 5.0f, 8, noseColor, noseColor, TRUE);
}

void Mole::Appear(float stayTime)
{
	state_ = State::Rising;
	height_ = 0.0f;
	stayTimer_ = stayTime;
}

bool Mole::CanBeHit() const
{
	return (state_ == State::Rising || state_ == State::Staying || state_ == State::Sinking) && height_ > 0.3f;
}

bool Mole::HitTest(VECTOR attackCenter, float attackRadius) const
{
	if (!CanBeHit())
	{
		return false;
	}
	const float distance = VSize(VSub(BodyCenter(), attackCenter));
	return distance <= RADIUS + attackRadius;
}

void Mole::Hit()
{
	state_ = State::Stunned;
	stunTimer_ = STUN_TIME;
}

VECTOR Mole::BodyCenter() const
{
	const float y = HIDDEN_DEPTH + (MAX_RISE - HIDDEN_DEPTH) * height_;
	return VGet(holePosition_.x, y, holePosition_.z);
}
