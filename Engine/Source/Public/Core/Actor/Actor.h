// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Object/Object.h"

#include "Core/Component/SceneComponent.h"
#include "Core/Manager/TickManager.h"
#include "Core/Math/Vector2D.h"

#include <memory>


struct FBox2D;


struct FActorSpawnParameters : public FObjectSpawnParameters
{
	FVector2D Location = FVector2D::ZeroVector;

	explicit FActorSpawnParameters(const FVector2D& location = FVector2D::ZeroVector, const std::string& name = "Actor")
		: FObjectSpawnParameters(name), Location(location)
	{
	}
};

class AActor : public OObject
{
	friend struct std::default_delete<AActor>;

	bool bIsBeginPlay = false;
	bool bIsTickable = true;
	u32 RegistryTickIndex = UINT32_MAX;

	std::unique_ptr<OSceneComponent> RootSceneComponent = nullptr;
	std::vector<std::unique_ptr<OObject>> ChildrenObjects;
	std::vector<std::unique_ptr<AActor>> ChildrenActors;

protected:
	explicit AActor(const FActorSpawnParameters& actorSpawnParameters = FActorSpawnParameters());
	virtual ~AActor() override;

	virtual void PreInitializeComponents();
	virtual void InitializeComponent();
	virtual void PostInitializeComponents();

	virtual void Tick(float deltaTime);

public:
	virtual void DoInitialize() final;

	virtual void BeginPlay();
	virtual void EndPlay();
	virtual void DoTick(float deltaTime) final;

	void AddSubObject(std::unique_ptr<OObject> object)
	{
		ChildrenObjects.push_back(std::move(object));
	}

	void RemoveSubObject(OObject* object)
	{
		const auto It = std::ranges::find_if(ChildrenObjects,
			[object](const std::unique_ptr<OObject>& ptr)
			{
				return ptr.get() == object;
			});

		if (It != ChildrenObjects.end())
		{
			ChildrenObjects.erase(It);
		}
	}

	void AddSubActor(std::unique_ptr<AActor> actor)
	{
		ChildrenActors.push_back(std::move(actor));
		if (bIsBeginPlay)
		{
			ChildrenActors.back()->BeginPlay();
		}
	}

	void RemoveSubActor(AActor* actor)
	{
		const auto It = std::ranges::find_if(ChildrenActors,
			[actor](const std::unique_ptr<AActor>& ptr)
			{
				return ptr.get() == actor;
			});

		if (It != ChildrenActors.end())
		{
			(*It)->EndPlay();
			ChildrenActors.erase(It);
		}
	}

	//setters
	void SetRootSceneComponent(std::unique_ptr<OSceneComponent> rootSceneComponent);

	void SetLocation(const FVector2D& location) const
	{
		RootSceneComponent->SetLocation(location);
	}

	void SetIsTickable(const bool isTickable)
	{
		if (isTickable == true && bIsTickable == false && bIsBeginPlay)
		{
			TickManager::GetInstance().AddActor(this);
		}
		else if (isTickable == false && bIsTickable == true && bIsBeginPlay)
		{
			TickManager::GetInstance().RemoveActor(this);
		}

		bIsTickable = isTickable;
	}

	void SetRegistryTickIndex(const u32& registryIndex)
	{
		RegistryTickIndex = registryIndex;
	}

	//getters
	FVector2D GetLocation() const
	{
		if (!RootSceneComponent)
		{
			return {0, 0};
		}

		return RootSceneComponent->GetWorldLocation();
	}

	OSceneComponent* GetRootSceneComponent() const
	{
		return RootSceneComponent.get();
	}

	bool GetIsTickable() const
	{
		return bIsTickable;
	}

	u32 GetRegistryTickIndex() const
	{
		return RegistryTickIndex;
	}
};