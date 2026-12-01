#pragma once
#include <random>
#include <vector>
#include "Mole.h"

// どの穴からいつもぐらを出すかを決めるクラス
// 経過時間に応じて出現間隔・滞在時間を短くし、同時に出る数を増やす
class MoleSpawner
{
public:
	void Init(std::vector<Mole>& moles);
	void Update(float deltaTime, float elapsedRatio, std::vector<Mole>& moles);

	int MaxSimultaneous(float elapsedRatio) const;

private:
	int CountActive(const std::vector<Mole>& moles) const;
	void SpawnOne(std::vector<Mole>& moles, float stayTime);

	std::mt19937 random_;
	float spawnTimer_ = 0.0f;
};
