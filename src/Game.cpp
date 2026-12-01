#include "Game.h"
#include <algorithm>

namespace
{
	constexpr int BASE_SCORE = 100;
	constexpr int COMBO_BONUS = 20;
}

void Game::Init()
{
	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);
	SetUseLighting(TRUE);
	SetLightDirection(VGet(0.4f, -1.0f, 0.5f));

	field_.Init();
	moles_.clear();
	for (const VECTOR& hole : field_.HolePositions())
	{
		moles_.emplace_back(hole);
	}
	player_.Init();
	camera_.Init(player_.Position());
	scene_ = Scene::Title;
}

void Game::Update(float deltaTime)
{
	// ウィンドウのドラッグなどで止まったときに一気に進まないようにする
	deltaTime = std::min(deltaTime, 0.1f);
	input_.Update();

	switch (scene_)
	{
	case Scene::Title:
		if (input_.IsTrigger(KEY_INPUT_SPACE))
		{
			StartPlay();
		}
		break;
	case Scene::Playing:
		UpdatePlaying(deltaTime);
		break;
	case Scene::Result:
		for (Mole& mole : moles_)
		{
			mole.Update(deltaTime);
		}
		if (input_.IsTrigger(KEY_INPUT_SPACE))
		{
			Init();
		}
		break;
	}

	camera_.Update(deltaTime, player_.Position());
}

void Game::Draw() const
{
	DrawBox(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, GetColor(120, 190, 240), TRUE);

	camera_.Apply();
	field_.Draw();
	for (const Mole& mole : moles_)
	{
		mole.Draw();
	}
	player_.Draw();

	switch (scene_)
	{
	case Scene::Title:
		hud_.DrawTitle();
		break;
	case Scene::Playing:
		hud_.DrawPlaying(remainingTime_, score_, combo_);
		break;
	case Scene::Result:
		hud_.DrawResult(score_, hitCount_, bestCombo_);
		break;
	}
}

void Game::StartPlay()
{
	scene_ = Scene::Playing;
	remainingTime_ = TIME_LIMIT;
	score_ = 0;
	hitCount_ = 0;
	combo_ = 0;
	bestCombo_ = 0;
	spawner_.Init(moles_);
}

void Game::UpdatePlaying(float deltaTime)
{
	remainingTime_ -= deltaTime;
	if (remainingTime_ <= 0.0f)
	{
		remainingTime_ = 0.0f;
		scene_ = Scene::Result;
		return;
	}

	player_.Update(deltaTime, input_, field_);

	const float elapsedRatio = 1.0f - remainingTime_ / TIME_LIMIT;
	spawner_.Update(deltaTime, elapsedRatio, moles_);
	for (Mole& mole : moles_)
	{
		mole.Update(deltaTime);
	}

	if (player_.IsAttackFrame())
	{
		ResolveAttack();
	}
}

void Game::ResolveAttack()
{
	bool hitAny = false;
	for (Mole& mole : moles_)
	{
		if (mole.HitTest(player_.AttackCenter(), Player::ATTACK_RADIUS))
		{
			mole.Hit();
			hitAny = true;
			++hitCount_;
			++combo_;
			bestCombo_ = std::max(bestCombo_, combo_);
			score_ += BASE_SCORE + COMBO_BONUS * (combo_ - 1);
		}
	}
	// 空振りでコンボが切れる
	if (!hitAny)
	{
		combo_ = 0;
	}
}
