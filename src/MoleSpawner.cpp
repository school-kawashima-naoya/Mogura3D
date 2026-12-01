#include "MoleSpawner.h"
#include <algorithm>

namespace
{
	// 開始時 → 終了直前 の値。間は経過時間の割合で線形補間する
	constexpr float SPAWN_INTERVAL_START = 1.2f;
	constexpr float SPAWN_INTERVAL_END = 0.35f;
	constexpr float STAY_TIME_START = 1.4f;
	constexpr float STAY_TIME_END = 0.6f;
	constexpr int MAX_SIMULTANEOUS_START = 1;
	constexpr int MAX_SIMULTANEOUS_END = 4;

	float Lerp(float a, float b, float t)
	{
		return a + (b - a) * t;
	}
}

void MoleSpawner::Init(std::vector<Mole>& moles)
{
	random_.seed(std::random_device{}());
	spawnTimer_ = SPAWN_INTERVAL_START;
	(void)moles;
}

void MoleSpawner::Update(float deltaTime, float elapsedRatio, std::vector<Mole>& moles)
{
	const float t = std::clamp(elapsedRatio, 0.0f, 1.0f);

	spawnTimer_ -= deltaTime;
	if (spawnTimer_ > 0.0f)
	{
		return;
	}
	spawnTimer_ = Lerp(SPAWN_INTERVAL_START, SPAWN_INTERVAL_END, t);

	if (CountActive(moles) >= MaxSimultaneous(t))
	{
		return;
	}
	SpawnOne(moles, Lerp(STAY_TIME_START, STAY_TIME_END, t));
}

int MoleSpawner::MaxSimultaneous(float elapsedRatio) const
{
	const float t = std::clamp(elapsedRatio, 0.0f, 1.0f);
	return MAX_SIMULTANEOUS_START + static_cast<int>((MAX_SIMULTANEOUS_END - MAX_SIMULTANEOUS_START + 1) * t * 0.999f);
}

int MoleSpawner::CountActive(const std::vector<Mole>& moles) const
{
	return static_cast<int>(std::count_if(moles.begin(), moles.end(),
		[](const Mole& mole) { return !mole.IsHidden(); }));
}

void MoleSpawner::SpawnOne(std::vector<Mole>& moles, float stayTime)
{
	std::vector<Mole*> hidden;
	for (Mole& mole : moles)
	{
		if (mole.IsHidden())
		{
			hidden.push_back(&mole);
		}
	}
	if (hidden.empty())
	{
		return;
	}
	std::uniform_int_distribution<int> pick(0, static_cast<int>(hidden.size()) - 1);
	hidden[pick(random_)]->Appear(stayTime);
}
