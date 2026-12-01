#pragma once
#include <vector>
#include "DxLib.h"

// 地面と穴の配置を持つクラス
class Field
{
public:
	static constexpr int HOLE_ROWS = 3;
	static constexpr int HOLE_COLUMNS = 3;
	static constexpr float HOLE_SPACING = 120.0f;
	static constexpr float HOLE_RADIUS = 30.0f;
	static constexpr float GROUND_HALF_SIZE = 260.0f;

	void Init();
	void Draw() const;

	const std::vector<VECTOR>& HolePositions() const { return holePositions_; }

	// プレイヤーが地面の外に出ないように位置を補正する
	VECTOR ClampInside(VECTOR position, float margin) const;

private:
	void DrawHole(VECTOR center) const;

	std::vector<VECTOR> holePositions_;
};
