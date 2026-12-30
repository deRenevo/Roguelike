// Copyright deRenevo. All rights reserved.

#include "Core/Component/Component.h"

#include "Core/Component/SceneComponent.h"
#include "Core/Manager/TickManager.h"

OComponent::OComponent() : OComponent(nullptr, "Component")
{
}

OComponent::OComponent(const std::string& name) : OComponent(nullptr, name)
{
}

OComponent::OComponent(AActor* owner) : OComponent(owner, "Component")
{
}

OComponent::OComponent(AActor* owner, const std::string& name) : OObject(FObjectSpawnParameters(name))
{
	OComponent::SetOwner(owner);
}

OComponent::~OComponent()
{
	
}

void OComponent::DoTick(float deltaTime)
{
	if (GetIsPendingKill() || !bIsActive) return;
	Tick(deltaTime);
}

void OComponent::BeginPlay()
{
	if (bIsBeginPlay) return;
	bIsBeginPlay = true;

	TickManager::GetInstance().AddComponent(this);
}

void OComponent::EndPlay()
{
	if (!bIsBeginPlay) return;

	TickManager::GetInstance().RemoveComponent(this);
}

void OComponent::OnAttach()
{
}

void OComponent::OnDetach()
{
}

void OComponent::Tick(const float deltaTime)
{
}
