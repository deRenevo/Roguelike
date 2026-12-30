// Copyright deRenevo. All rights reserved.

#include  "Block/Floor.h"

#include "Core/Component/SpriteComponent.h"
#include "Core/Factory/ComponentFactory.h"

AFloor::AFloor(const FFloorActorSpawnParameters& actorSpawnParameters) : AActor(actorSpawnParameters)
{
	FloorRenderSpriteComponent = FComponentFactory::SpawnComponent<OSpriteComponent>(this, actorSpawnParameters.RenderLayer);
	FloorRenderSpriteComponent->LoadTexture(actorSpawnParameters.TexturePath);
}
