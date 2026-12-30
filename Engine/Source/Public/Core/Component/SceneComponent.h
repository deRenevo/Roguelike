// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Component/Component.h"

#include "Core/Math/Vector2D.h"

#include <memory>

struct FBox2D;

class OSceneComponent : public OComponent
{
	std::vector<std::unique_ptr<OComponent>> ChildrenComponent;
	FVector2D Location = FVector2D::ZeroVector;

public:
	OSceneComponent();
	explicit OSceneComponent(const std::string& name);
	explicit OSceneComponent(AActor* owner);
	OSceneComponent(AActor* owner, const FVector2D& location);
	OSceneComponent(const FVector2D& location, const std::string& name);
	OSceneComponent(AActor* owner, const FVector2D& location, const std::string& name);

	virtual ~OSceneComponent() override;
	
protected:
	virtual void Tick(float deltaTime) override;
public:

	virtual void BeginPlay() override;
	virtual void EndPlay() override;
	void SetLocation(const FVector2D& location);
	void AddChild(std::unique_ptr<OComponent> child);
	void RemoveChild(OComponent* child);

	//setters
	virtual void SetOwner(AActor* owner) override
	{
		OComponent::SetOwner(owner);

		for (const std::unique_ptr<OComponent>& Child : ChildrenComponent)
		{
			Child->SetOwner(owner);
		}
	}

	//getters
	FVector2D GetLocation() const
	{
		return Location;
	}

	FVector2D GetWorldLocation() const
	{
		if (GetParent())
		{
			const FVector2D ParentLocation = GetParent()->GetWorldLocation();
			return {ParentLocation.X + Location.X, ParentLocation.Y + Location.Y};
		}

		return Location;
	}
};
