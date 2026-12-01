#pragma once
#include "DxLib.h"

class Input;
class Field;

// キーボードで動かすプレイヤー。スペースでハンマーを振る
class Player
{
public:
	static constexpr float RADIUS = 18.0f;
	static constexpr float ATTACK_RADIUS = 26.0f;

	void Init();
	void Update(float deltaTime, const Input& input, const Field& field);
	void Draw() const;

	VECTOR Position() const { return position_; }

	// このフレームで攻撃判定を出すか (振り下ろした瞬間だけ true)
	bool IsAttackFrame() const { return attackFrame_; }
	VECTOR AttackCenter() const;

private:
	VECTOR position_ = VGet(0.0f, 0.0f, 0.0f);
	float yaw_ = 0.0f;  // 0 = +Z 方向を向く
	float swingTimer_ = 0.0f;
	bool attackFrame_ = false;
};
