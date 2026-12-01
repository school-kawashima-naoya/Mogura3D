#include "Field.h"
#include <algorithm>
#include <cmath>

namespace
{
	constexpr int HOLE_SEGMENTS = 24;
}

void Field::Init()
{
	holePositions_.clear();
	for (int row = 0; row < HOLE_ROWS; ++row)
	{
		for (int column = 0; column < HOLE_COLUMNS; ++column)
		{
			const float x = (column - (HOLE_COLUMNS - 1) * 0.5f) * HOLE_SPACING;
			const float z = (row - (HOLE_ROWS - 1) * 0.5f) * HOLE_SPACING;
			holePositions_.push_back(VGet(x, 0.0f, z));
		}
	}
}

void Field::Draw() const
{
	// 地面は上面が y = 0 になる薄い箱
	DrawCube3D(VGet(-GROUND_HALF_SIZE, -10.0f, -GROUND_HALF_SIZE),
		VGet(GROUND_HALF_SIZE, 0.0f, GROUND_HALF_SIZE),
		GetColor(90, 160, 70), GetColor(0, 0, 0), TRUE);

	for (const VECTOR& hole : holePositions_)
	{
		DrawHole(hole);
	}
}

VECTOR Field::ClampInside(VECTOR position, float margin) const
{
	const float limit = GROUND_HALF_SIZE - margin;
	position.x = std::clamp(position.x, -limit, limit);
	position.z = std::clamp(position.z, -limit, limit);
	return position;
}

void Field::DrawHole(VECTOR center) const
{
	// 地面とのちらつきを防ぐため、少しだけ浮かせた円を扇形の三角形で描く
	const float y = 0.5f;
	const unsigned int color = GetColor(40, 25, 15);
	for (int i = 0; i < HOLE_SEGMENTS; ++i)
	{
		const float a0 = DX_TWO_PI_F * i / HOLE_SEGMENTS;
		const float a1 = DX_TWO_PI_F * (i + 1) / HOLE_SEGMENTS;
		const VECTOR p0 = VGet(center.x + std::cos(a0) * HOLE_RADIUS, y, center.z + std::sin(a0) * HOLE_RADIUS);
		const VECTOR p1 = VGet(center.x + std::cos(a1) * HOLE_RADIUS, y, center.z + std::sin(a1) * HOLE_RADIUS);
		DrawTriangle3D(VGet(center.x, y, center.z), p1, p0, color, TRUE);
	}
}
