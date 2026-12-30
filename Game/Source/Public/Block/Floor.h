// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Actor/Actor.h"

class OSpriteComponent;

struct FFloorActorSpawnParameters : public FActorSpawnParameters
{
	std::string TexturePath = "";
	u8 RenderLayer = 64;

	explicit FFloorActorSpawnParameters(const std::string_view& texturePath = "ErrorTexturePath", const u8 renderLayer = 64,
		const FVector2D& location = FVector2D::ZeroVector, const std::string& name = "Floor")
			: FActorSpawnParameters(location, name), TexturePath(texturePath), RenderLayer(renderLayer)
	{
	}
};

class AFloor : public AActor
{
	OSpriteComponent* FloorRenderSpriteComponent = nullptr;

public:
	explicit AFloor(const FFloorActorSpawnParameters& actorSpawnParameters = FFloorActorSpawnParameters());

	OSpriteComponent* GetSpriteComponent() const
	{
		return FloorRenderSpriteComponent;
	}
};
