// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Actor/Pawn.h"
#include "Core/Game/GameMode.h"
#include "Core/Scene/Scene.h"

#include "Core/Actor/Actor.h"
#include "Core/Actor/PlayerController.h"
#include "Core/Application/Engine.h"
#include "Core/Component/AnimationComponent.h"
#include "Core/Component/CollisionComponent.h"
#include "Core/Component/StaticSpriteComponent.h"
#include "Core/Factory/ObjectFactory.h"
#include "Core/Factory/ComponentFactory.h"
#include "Core/Manager/InputManager.h"
#include "Core/Manager/SceneManager.h"
#include "Core/Utility/DrawUtility.h"


class MenuHUD;
class WButton;


//====== Test code


class OTestObject : public OObject
{
	/**
	* Considers distance passed
	*/
	float TotalDistance = 0;

public:
	explicit OTestObject(const FObjectSpawnParameters& objectSpawnParameters) : OObject(objectSpawnParameters)
	{
	}

	void AddDistance(const float delta)
	{
		TotalDistance += delta;
	}

	float GetDist() const
	{
		return TotalDistance;
	}
};

class TestHUD : public HUD
{
	/**
	 * Draw Total Distance
	*/
	float Dist = 0;

protected:
	void Draw() override
	{
		DrawUtility::DrawTextWithOneColor(std::string("TotalDist: " + std::to_string(Dist)).c_str(), 15, 75, 20, RAYWHITE);
	}

public:
	void SetDist(const float& dist)
	{
		Dist = dist;
	}
};

class ATestPawn : public APawn
{
public:
	virtual void SetupPlayerInputComponent(InputManager& inputManager) override
	{
		SubscribeKey(KeyboardKey::KEY_ESCAPE, EInputType::Pressed,
			[](void)
			{
				OEngine::GetInstance().Stop();
			});
		SubscribeKey(KeyboardKey::KEY_A, EInputType::Held,
			[this](void)
			{
				this->Move({-1, 0});
			});
		SubscribeKey(KeyboardKey::KEY_D, EInputType::Held,
			[this](void)
			{
				this->Move({1, 0});
			});
		SubscribeKey(KeyboardKey::KEY_W, EInputType::Held,
			[this](void)
			{
				this->Move({0, -1});
			});
		SubscribeKey(KeyboardKey::KEY_S, EInputType::Held,
			[this](void)
			{
				this->Move({0, 1});
			});
		SubscribeKey(KeyboardKey::KEY_LEFT_SHIFT, EInputType::Pressed,
			[this](void)
			{
				this->SetFastMove(true);
			});
		SubscribeKey(KeyboardKey::KEY_LEFT_SHIFT, EInputType::Released,
			[this](void)
			{
				this->SetFastMove(false);
			});
		SubscribeKey(KeyboardKey::KEY_R, EInputType::Pressed,
			[this](void)
			{
				this->LoadScene();
			});
	}

	FVector2D InputMove = FVector2D::ZeroVector;
	i32 MoveSpeed = 100;
	i32 FastMoveSpeed = 400;
	bool bIsFastMove = false;
	OTestObject* RawTestObject = nullptr;
	TestHUD* RawTestHud = nullptr;

protected:
	virtual void Tick(const float deltaTime) override
	{
		APawn::Tick(deltaTime);
		const FVector2D Location = GetLocation();
		
		const FVector2D InputMoveNormalized = InputMove.Normalized();
		
		const FVector2D NewLocation = {Location.X + InputMoveNormalized.X * (bIsFastMove ? FastMoveSpeed : MoveSpeed) * deltaTime,
			Location.Y + InputMoveNormalized.Y * (bIsFastMove ? FastMoveSpeed : MoveSpeed) * deltaTime};
		SetLocation(NewLocation);
		RawTestObject->AddDistance(FVector2D::Distance(Location, NewLocation));
		RawTestHud->SetDist(RawTestObject->GetDist());
		InputMove = {0, 0};
	}

public:
	ATestPawn()
	{
		const auto StaticSprite = FComponentFactory::SpawnComponent<OStaticSpriteComponent>(this, 128);
		StaticSprite->UpdateSprite("Assets/block.png");
		StaticSprite->GetCollisionComponent()->SetStatic(false);
		StaticSprite->SetAlignment({-static_cast<float>(StaticSprite->GetSpriteComponent()->GetTexture()->width / 2),
			-static_cast<float>(StaticSprite->GetSpriteComponent()->GetTexture()->height / 2)});
		StaticSprite->SetCollisionSize({64, 10});
		StaticSprite->GetCollisionComponent()->SetAlignment({-32, 30});

		const auto Animation = FComponentFactory::SpawnComponent<OAnimationComponent>(this, 128);
		Animation->LoadTexture("Assets/LoadAnimationSheet_1.png", 33, 0.01f);
		Animation->SetRenderAlignment({-64.f, -64.f});
		Animation->SetDepthKey(28.f);

		const auto Camera = FComponentFactory::SpawnComponent<OCameraComponent>(this);
		Camera->SetZoom(1.f);
		SceneManager::GetInstance().GetScene()->SetRootCameraComponent(Camera);

		RawTestObject = FObjectFactory::SpawnDefaultObject<OTestObject>(this, FObjectSpawnParameters("ConsidersDistance"));

		auto TestHud = std::make_unique<TestHUD>();
		RawTestHud = TestHud.get();
		SceneManager::GetInstance().AddToViewport(std::move(TestHud));
	}

public:
	void OnCollisionStart() const
	{
		//SpriteComponent->SetIsVisible(true);
	}

	void OnCollisionEnd() const
	{
		//SpriteComponent->SetIsVisible(false);
	}

	void Move(const FVector2D deltaMove)
	{
		InputMove = {InputMove.X + deltaMove.X, InputMove.Y + deltaMove.Y};
	}

	void SetFastMove(const bool isFastMove)
	{
		bIsFastMove = isFastMove;
	}

	static void LoadScene();
};

class OTestGameMode : public OGameMode
{

public:
	explicit OTestGameMode(const std::function<APawn*()>& pawnClass)
		: OGameMode(
			  [](void)
			  {
				  return new APlayerController();
			  },
			  pawnClass)
	{
	}
};

// ==========================

class OMenuScene : public OScene
{

public:
	virtual ~OMenuScene() override;

private:
protected:
	virtual void SceneConstruction() override;
	virtual void Tick(float deltaTick) override;
};
