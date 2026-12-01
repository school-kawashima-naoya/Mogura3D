#pragma once
#include <vector>
#include "Field.h"
#include "GameCamera.h"
#include "Hud.h"
#include "Input.h"
#include "Mole.h"
#include "MoleSpawner.h"
#include "Player.h"

// タイトル → プレイ → 結果 の流れと、各オブジェクトの更新・描画をまとめる
class Game
{
public:
	static constexpr int SCREEN_WIDTH = 1280;
	static constexpr int SCREEN_HEIGHT = 720;
	static constexpr float TIME_LIMIT = 60.0f;

	void Init();
	void Update(float deltaTime);
	void Draw() const;

private:
	enum class Scene
	{
		Title,
		Playing,
		Result,
	};

	void StartPlay();
	void UpdatePlaying(float deltaTime);
	void ResolveAttack();

	Scene scene_ = Scene::Title;
	Input input_;
	Field field_;
	Player player_;
	GameCamera camera_;
	MoleSpawner spawner_;
	Hud hud_;
	std::vector<Mole> moles_;

	float remainingTime_ = TIME_LIMIT;
	int score_ = 0;
	int hitCount_ = 0;
	int combo_ = 0;
	int bestCombo_ = 0;
};
