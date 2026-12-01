#include "Player.h"
#include <cmath>
#include "Field.h"
#include "Input.h"

namespace
{
	constexpr float MOVE_SPEED = 220.0f;
	constexpr float SWING_TIME = 0.25f;
	constexpr float ATTACK_REACH = 34.0f;  // 体の中心からハンマーの頭までの距離
}

void Player::Init()
{
	position_ = VGet(0.0f, 0.0f, -200.0f);
	yaw_ = 0.0f;
	swingTimer_ = 0.0f;
	attackFrame_ = false;
}

void Player::Update(float deltaTime, const Input& input, const Field& field)
{
	VECTOR move = VGet(0.0f, 0.0f, 0.0f);
	if (input.IsDown(KEY_INPUT_W) || input.IsDown(KEY_INPUT_UP)) move.z += 1.0f;
	if (input.IsDown(KEY_INPUT_S) || input.IsDown(KEY_INPUT_DOWN)) move.z -= 1.0f;
	if (input.IsDown(KEY_INPUT_D) || input.IsDown(KEY_INPUT_RIGHT)) move.x += 1.0f;
	if (input.IsDown(KEY_INPUT_A) || input.IsDown(KEY_INPUT_LEFT)) move.x -= 1.0f;

	// 振っている間は動けない
	if (swingTimer_ <= 0.0f && VSize(move) > 0.0f)
	{
		move = VNorm(move);
		position_ = VAdd(position_, VScale(move, MOVE_SPEED * deltaTime));
		position_ = field.ClampInside(position_, RADIUS);
		yaw_ = std::atan2(move.x, move.z);
	}

	attackFrame_ = false;
	if (swingTimer_ > 0.0f)
	{
		const float before = swingTimer_;
		swingTimer_ -= deltaTime;
		// 振り下ろしが半分を過ぎた瞬間に 1 回だけ当たり判定を出す
		if (before > SWING_TIME * 0.5f && swingTimer_ <= SWING_TIME * 0.5f)
		{
			attackFrame_ = true;
		}
	}
	else if (input.IsTrigger(KEY_INPUT_SPACE))
	{
		swingTimer_ = SWING_TIME;
	}
}

void Player::Draw() const
{
	const VECTOR forward = VGet(std::sin(yaw_), 0.0f, std::cos(yaw_));

	// 体
	DrawCapsule3D(VAdd(position_, VGet(0.0f, RADIUS, 0.0f)), VAdd(position_, VGet(0.0f, 60.0f, 0.0f)),
		RADIUS, 12, GetColor(60, 110, 220), GetColor(0, 0, 0), TRUE);

	// ハンマー: 振っている間は前に倒れる
	float swing = 0.0f;
	if (swingTimer_ > 0.0f)
	{
		const float t = 1.0f - swingTimer_ / SWING_TIME;
		swing = std::sin(t * DX_PI_F);
	}
	const VECTOR grip = VAdd(position_, VGet(0.0f, 50.0f, 0.0f));
	const float handleLength = 40.0f;
	const VECTOR handleDir = VAdd(VScale(VGet(0.0f, 1.0f, 0.0f), 1.0f - swing), VScale(forward, 0.2f + swing));
	const VECTOR head = VAdd(grip, VScale(VNorm(handleDir), handleLength));
	DrawCapsule3D(grip, head, 3.0f, 6, GetColor(150, 100, 60), GetColor(0, 0, 0), TRUE);
	DrawSphere3D(head, 12.0f, 10, GetColor(200, 200, 210), GetColor(0, 0, 0), TRUE);
}

VECTOR Player::AttackCenter() const
{
	const VECTOR forward = VGet(std::sin(yaw_), 0.0f, std::cos(yaw_));
	return VAdd(VAdd(position_, VScale(forward, ATTACK_REACH)), VGet(0.0f, 30.0f, 0.0f));
}
