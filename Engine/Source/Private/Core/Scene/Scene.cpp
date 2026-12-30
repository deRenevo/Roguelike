// Copyright deRenevo. All rights reserved.

#include "Core/Scene/Scene.h"

#include "Core/Actor/Actor.h"
#include "Core/Game/GameMode.h"
#include "Core/Manager/CollisionManager.h"
#include "Core/Manager/InputManager.h"
#include "Core/Manager/RenderManager.h"
#include "Core/Manager/TickManager.h"

#include <algorithm>
#include <memory>

OScene::~OScene() = default;

void OScene::OnEnter()
{
	PreSceneConstruction();
	SceneConstruction();
	PostSceneConstruction();

	if (GameMode)
	{
		GameMode->BeginPlay();
	}
}

void OScene::OnExit()
{
	for (const auto& Actor : ActorsOnScene)
	{
		Actor->EndPlay();
	}
	
	SetIsPendingKill();
}

void OScene::DoTick(float deltaTime)
{
	if (GetIsPendingKill())
		return; // if starting process deleting object thet stop Function 
	Tick(deltaTime);
}

void OScene::DoDraw()
{
	if (GetIsPendingKill())
		return; // if starting process deleting object thet stop Function 

	if (RootCameraComponent)
	{
		BeginMode2D(RootCameraComponent->GetCamera());
		RenderManager::GetInstance().Render(RootCameraComponent->GetViewBox());
		EndMode2D();
	}
}

void OScene::Tick(const float deltaTime)
{
	TickManager::GetInstance().Tick(deltaTime);
	CollisionManager::GetInstance().Tick(deltaTime);
}

void OScene::SceneConstruction()
{

}

void OScene::PreSceneConstruction()
{

}

void OScene::PostSceneConstruction()
{

}

std::vector<AActor*> OScene::GetActorsOnScene() const
{
	std::vector<AActor*> Actors;
	for (const std::unique_ptr<AActor>& Actor : ActorsOnScene)
	{
		if (Actor && !Actor->GetIsPendingKill())
		{
			Actors.push_back(Actor.get());
		}
	}

	return Actors;
}

void OScene::AddActorToScene(std::unique_ptr<AActor> actor)
{
	actor->DoInitialize();
	actor->BeginPlay();
	ActorsOnScene.push_back(std::move(actor));
}

void OScene::RemoveActorOnScene(AActor* actor)
{
	const auto It = std::ranges::find_if(ActorsOnScene,
		[actor](const std::unique_ptr<AActor>& ptr)
		{
			return ptr.get() == actor;
		});

	if (It != ActorsOnScene.end())
	{
		(*It)->EndPlay();
		ActorsOnScene.erase(It);
	}
}

void OScene::AddObjectToScene(std::unique_ptr<OObject> object)
{
	ObjectsOnScene.push_back(std::move(object));
}

void OScene::RemoveObjectOnScene(OObject* object)
{
	const auto It = std::ranges::find_if(ObjectsOnScene,
		[object](const std::unique_ptr<OObject>& ptr)
		{
			return ptr.get() == object;
		});
	
	if (It != ObjectsOnScene.end())
	{
		ObjectsOnScene.erase(It);
	}
}
