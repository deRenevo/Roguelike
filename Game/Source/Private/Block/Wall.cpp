// Copyright deRenevo. All rights reserved.

#include "Block/Wall.h"

#include "Core/Component/CollisionComponent.h"
#include "Core/Component/StaticSpriteComponent.h"
#include "Core/Factory/ComponentFactory.h"

AWall::AWall(FWallActorSpawnParameters const& wallActorSpawnParameters) : AActor(wallActorSpawnParameters)
{
	WallStaticSpriteComponent = FComponentFactory::SpawnComponent<OStaticSpriteComponent>(
		this, wallActorSpawnParameters.Name + "StaticSpriteComponent", wallActorSpawnParameters.RenderLayer);
	WallStaticSpriteComponent->UpdateSprite(wallActorSpawnParameters.TexturePath);
}
