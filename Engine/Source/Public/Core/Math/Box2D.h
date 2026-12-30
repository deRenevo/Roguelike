// Copyright deRenevo. All rights reserved.

#pragma once

#include <algorithm>

#include "Vector2D.h"

struct FBox2D
{
	FVector2D Location = FVector2D::ZeroVector; // Location is center
	FVector2D Size = FVector2D::ZeroVector; //X == Width Y == Height

	constexpr FBox2D() = default;

	constexpr FBox2D(const float x, const float y, const float width, const float height) : Location(x, y), Size(width, height)
	{
	}

	constexpr FBox2D(const FVector2D& location, const FVector2D& size) : Location(location), Size(size)
	{
	}

	explicit constexpr operator Rectangle() const
	{
		return {.x = Location.X, .y = Location.Y, .width = Size.X, .height = Size.Y};
	}

	constexpr FVector2D Max() const
	{
		return {Location.X + Size.X / 2, Location.Y + Size.Y / 2};
	}

	constexpr FVector2D Min() const
	{
		return {Location.X - Size.X / 2, Location.Y - Size.Y / 2};
	}

	constexpr FVector2D Extent() const
	{
		return {Size.X / 2, Size.Y / 2};
	}

	constexpr FVector2D Center() const
	{
		return Location;
	}

	constexpr void SetCenter(const FVector2D& center)
	{
		Location = center;
	}

	constexpr Rectangle ToRectangle() const
	{
		return Rectangle{.x = Location.X, .y = Location.Y, .width = Size.X, .height = Size.Y};
	}

	constexpr void SetExtent(const FVector2D& extent)
	{
		Size = {extent.X * 2, extent.Y * 2};
	}

	constexpr void SetSize(const FVector2D& size)
	{
		Size = {std::max(0.f, size.X), std::max(0.f, size.Y)};
	}

	constexpr FVector2D GetLocation() const
	{
		return Location;
	}

	constexpr FVector2D GetSize() const
	{
		return Size;
	}
};
