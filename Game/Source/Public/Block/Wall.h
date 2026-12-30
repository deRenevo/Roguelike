// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Actor/Actor.h"

class OStaticSpriteComponent;

struct FWallActorSpawnParameters : public FActorSpawnParameters
{
	std::string TexturePath = "";
	i32 RenderLayer = 64;

	explicit FWallActorSpawnParameters(const std::string_view& texturePath = "ErrorTexturePath",
										const u8 renderLayer = 64,
										const FVector2D& location = FVector2D::ZeroVector, const std::string& name =
											"Wall") :
		FActorSpawnParameters(location, name), TexturePath(texturePath), RenderLayer(renderLayer)
	{

	}
};

class AWall : public AActor
{
	OStaticSpriteComponent* WallStaticSpriteComponent = nullptr;

public:
	explicit AWall(FWallActorSpawnParameters const& wallActorSpawnParameters = FWallActorSpawnParameters());

	OStaticSpriteComponent* GetSpriteComponent() const
	{
		return WallStaticSpriteComponent;
	}
};
