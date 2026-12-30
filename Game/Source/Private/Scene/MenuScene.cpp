// Copyright deRenevo. All rights reserved.

#include "Scene/MenuScene.h"

#include "Core/Actor/PlayerStart.h"
#include "Core/Factory/ActorFactory.h"
#include "Core/Manager/SceneManager.h"
#include "Core/Math/Vector2D.h"

#include "Block/Floor.h"
#include "Block/Wall.h"
#include "HUD/DebugHUD.h"
#include "HUD/MenuHUD.h"

#include "raylib.h"

#include <memory>

void OMenuScene::SceneConstruction()
{
	SetGameMode(std::make_unique<OTestGameMode>(
		[](void)
		{
			return new ATestPawn();
		}));
	APlayerStart* PlayerStart = new APlayerStart(FVector2D(960, 960));
	AddActorToScene(std::unique_ptr<APlayerStart>(PlayerStart));

	OScene::SceneConstruction();
	//SceneManager::GetInstance().AddToViewport(std::move(std::make_unique<MenuHUD>()));
	SceneManager::GetInstance().AddToViewport(std::move(std::make_unique<DebugHUD>()));

	for (i32 i = 0; i < 200; ++i)
	{
		for (i32 j = 0; j < 200; ++j)
		{

			if (i == 0 || i == 199 || j == 0 || j == 199)
			{
				const auto SpawnParameters =
					FWallActorSpawnParameters("Assets/IndustrialTile_" + std::to_string(GetRandomValue(1, 4)) + ".png", 64,
						FVector2D(static_cast<float>(i * 32), static_cast<float>(j * 32)));

				auto Wall = FActorFactory::SpawnActor<AWall>(this, SpawnParameters);
				continue;
			}

			const auto SpawnParameters = FFloorActorSpawnParameters(
				"Assets/MainTestTile.png", 64, FVector2D(static_cast<float>(i * 32), static_cast<float>(j * 32)));
			auto Floor = FActorFactory::SpawnActor<AFloor>(this, SpawnParameters);
		}
	}

	for (i32 i = 10; i < 15; ++i)
	{
		const auto SpawnParameters =
			FWallActorSpawnParameters("Assets/Fence_1.png", 128, FVector2D(static_cast<float>(i * 128), static_cast<float>(980)));
		const auto Fence = FActorFactory::SpawnActor<AWall>(this, SpawnParameters);

		Fence->GetSpriteComponent()->SetCollisionSize(FVector2D(128, 10));
		Fence->GetSpriteComponent()->GetSpriteComponent()->SetRenderAlignment({0, -26});
		Fence->GetSpriteComponent()->GetCollisionComponent()->SetAlignment(FVector2D(0, 30));
	}
}

void OMenuScene::Tick(float deltaTick)
{
	OScene::Tick(deltaTick);
}

void ATestPawn::LoadScene()
{
	OEngine::GetInstance().LoadScene(std::make_unique<OMenuScene>());
}

OMenuScene::~OMenuScene()
{
}
