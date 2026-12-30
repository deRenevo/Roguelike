// Copyright deRenevo. All rights reserved.

#pragma once

#include <vector>

#include "Core/Component/CollisionComponent.h"

class OCollisionComponent;

class CollisionManager
{
	std::vector<OCollisionComponent*> CollisionComponents;

public:
	virtual ~CollisionManager() = default;
	virtual void Tick(float deltaTime);

	void AddCollisionComponent(OCollisionComponent* collisionComponent)
	{
		const u32 Size = static_cast<u32>(CollisionComponents.size()); 
		if (Size == UINT32_MAX)
		{
			return;
		}
		
		collisionComponent->SetRegistryIndex(Size);
		CollisionComponents.push_back(collisionComponent);
	}

	void RemoveCollisionComponent(OCollisionComponent* collisionComponent)
	{
		if (collisionComponent->GetRegistryIndex() == UINT32_MAX)
		{
			return;
		}
		
		if (const u32 Last = CollisionComponents.size() - 1; collisionComponent->GetRegistryIndex() != Last)
		{
			CollisionComponents[collisionComponent->GetRegistryIndex()] = CollisionComponents[Last];
			CollisionComponents[collisionComponent->GetRegistryIndex()]->SetRegistryIndex(collisionComponent->GetRegistryIndex());
		}
		CollisionComponents.pop_back();
		collisionComponent->SetRegistryIndex(UINT32_MAX);
	}
	
	void ClearCollisionComponents()
	{
		CollisionComponents.clear();
	}

	//getters
	static CollisionManager& GetInstance()
	{
		static CollisionManager CM;
		return CM;
	}
};
