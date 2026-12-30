// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Object/Object.h"

#include "Core/Component/CameraComponent.h"
#include "Core/Game/GameMode.h"

class APlayerStart;

class OScene : public OObject
{
	std::vector<std::unique_ptr<AActor>> ActorsOnScene;
	std::vector<std::unique_ptr<OObject>> ObjectsOnScene;
	std::unique_ptr<OGameMode> GameMode;
	OCameraComponent* RootCameraComponent = nullptr;
	APlayerStart* PlayerStart = nullptr;

public:
	OScene() = default;
	virtual ~OScene() override;

	void OnEnter(); // -> Loading resources
	virtual void OnExit(); // -> Cleaning up resources

	virtual void DoTick(float deltaTime) final; //-> Start point for every frame is processed
	virtual void DoDraw() final;

protected:
	virtual void Tick(float deltaTime); //-> every frame is processed

	virtual void SceneConstruction(); //-> processed when changing priced
	virtual void PreSceneConstruction(); //-> processed before SceneConstruction
	virtual void PostSceneConstruction(); //-> processed after SceneConstruction

public:
	void AddActorToScene(std::unique_ptr<AActor> actor);
	void RemoveActorOnScene(AActor* actor);
	
	void AddObjectToScene(std::unique_ptr<OObject> object);
	void RemoveObjectOnScene(OObject* object);

	//setters
	void SetRootCameraComponent(OCameraComponent* rootCameraComponent)
	{
		RootCameraComponent = rootCameraComponent;
	}

	void SetGameMode(std::unique_ptr<OGameMode> gameMode)
	{
		GameMode = std::move(gameMode);
	}

	void SetPlayerStart(APlayerStart* playerStart)
	{
		PlayerStart = playerStart;
	}

	//getters
	std::vector<AActor*> GetActorsOnScene() const;
	
	OGameMode* GetGameMode() const
	{
		return GameMode.get();
	}

	APlayerStart* GetPlayerStart() const
	{
		return PlayerStart;
	}
};
