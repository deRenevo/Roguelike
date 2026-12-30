// Copyright deRenevo. All rights reserved.

#pragma once

#include <vector>


class AActor;
class OComponent;


class TickManager
{
	std::vector<AActor*> Actors;
	std::vector<OComponent*> Components;

public:
	void Tick(const float deltaTime) const;

	void AddActor(AActor* actor);
	void RemoveActor(AActor* actor);
	
	void AddComponent(OComponent* component);
	void RemoveComponent(OComponent* component);

	static TickManager& GetInstance()
	{
		static TickManager TM;
		return TM;
	}
};