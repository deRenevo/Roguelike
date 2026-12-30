// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Math/BasicTypes.h"

#include "raylib.h"

#include <vector>

namespace DrawUtility
{
	auto DrawTextWithOneColor(const char* text = "Hello Roguelike", i32 posX = 0, i32 posY = 8, i32 fontSize = 24, Color textColor =
								RAYWHITE, bool bIsCenter = false) -> void;
	void DrawTextWithTwoColor(const char* text = "Hello Roguelike", i32 posX = 0, i32 posY = 0, const std::vector<i32>&
								selectionNumElements = {0}, i32 fontSize = 24, Color mainColor = RAYWHITE, Color subColor = SKYBLUE,
							bool bIsCenter = false);
}
