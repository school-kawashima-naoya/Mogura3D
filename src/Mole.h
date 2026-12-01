#pragma once
#include "DxLib.h"

// 1 つの穴に住むもぐら。穴から出る → しばらく待つ → 引っ込む を繰り返す
class Mole
{
public:
	static constexpr float RADIUS = 22.0f;

	explicit Mole(VECTOR holePosition);

	void Update(float deltaTime);
	void Draw() const;

	// 隠れているときだけ出現できる
	bool IsHidden() const { return state_ == State::Hidden; }
	void Appear(float stayTime);

	// 攻撃が当たる状態か (地面から出ている間)
	bool CanBeHit() const;
	bool HitTest(VECTOR attackCenter, float attackRadius) const;
	void Hit();

private:
	enum class State
	{
		Hidden,
		Rising,
		Staying,
		Sinking,
		Stunned,
	};

	VECTOR BodyCenter() const;

	VECTOR holePosition_;
	State state_ = State::Hidden;
	float height_ = 0.0f;  // 0 = 穴の中, 1 = 完全に出ている
	float stayTimer_ = 0.0f;
	float stunTimer_ = 0.0f;
};
