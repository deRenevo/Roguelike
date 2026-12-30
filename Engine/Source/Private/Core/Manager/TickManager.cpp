// Copyright deRenevo. All rights reserved.

#include "Core/Manager/TickManager.h"

#include "Core/Actor/Actor.h"
#include "Core/Math/BasicTypes.h"


void TickManager::Tick(const float deltaTime) const
{
	for (auto& Actor : Actors)
	{
		Actor->DoTick(deltaTime);
	}

	for (auto& Component : Components)
	{
		Component->DoTick(deltaTime);
	}
}

void TickManager::AddActor(AActor* actor)
{
	const u32 Size = static_cast<u32>(Actors.size());
	if (Size == UINT32_MAX)
	{
		return;
	}

	actor->SetRegistryTickIndex(Size);
	Actors.push_back(actor);
}

void TickManager::RemoveActor(AActor* actor)
{
	if (actor->GetRegistryTickIndex() == UINT32_MAX)
	{
		return;
	}

	if (const u32 Last = static_cast<u32>(Actors.size() - 1); actor->GetRegistryTickIndex() != Last)
	{
		Actors[actor->GetRegistryTickIndex()] = Actors[Last];
		Actors[actor->GetRegistryTickIndex()]->SetRegistryTickIndex(actor->GetRegistryTickIndex());
	}
	Actors.pop_back();
	actor->SetRegistryTickIndex(UINT32_MAX);
}

void TickManager::AddComponent(OComponent* component)
{
	const u32 Size = static_cast<u32>(Components.size());
	if (Size == UINT32_MAX)
	{
		return;
	}

	component->SetRegistryTickIndex(Size);
	Components.push_back(component);
}

void TickManager::RemoveComponent(OComponent* component)
{
	if (component->GetRegistryTickIndex() == UINT32_MAX)
	{
		return;
	}

	if (const u32 Last = static_cast<u32>(Components.size() - 1); component->GetRegistryTickIndex() != Last)
	{
		Components[component->GetRegistryTickIndex()] = Components[Last];
		Components[component->GetRegistryTickIndex()]->SetRegistryTickIndex(component->GetRegistryTickIndex());
	}
	Components.pop_back();
	component->SetRegistryTickIndex(UINT32_MAX);
}
