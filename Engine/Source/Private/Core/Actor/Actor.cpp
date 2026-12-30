// Copyright deRenevo. All rights reserved.

#include "Core/Actor/Actor.h"

#include "Core/Manager/TickManager.h"

AActor::AActor(const FActorSpawnParameters& actorSpawnParameters) : OObject(actorSpawnParameters)
{
	RootSceneComponent = std::make_unique<OSceneComponent>("RootSceneComponent");
	RootSceneComponent->SetOwner(this);
	RootSceneComponent->SetLocation(actorSpawnParameters.Location);
}

void AActor::PreInitializeComponents()
{
}

void AActor::InitializeComponent()
{
}
void AActor::PostInitializeComponents()
{
}
void AActor::Tick(float deltaTime)
{
	
}

AActor::~AActor()
{
}

void AActor::DoInitialize()
{
	PreInitializeComponents();
	InitializeComponent();
	PostInitializeComponents();
}

void AActor::BeginPlay()
{
	if (bIsBeginPlay) return;
	bIsBeginPlay = true;

	if (bIsTickable)
	{
		TickManager::GetInstance().AddActor(this);
	}

	RootSceneComponent->BeginPlay();

	for (const auto& Child : ChildrenActors)
	{
		Child->BeginPlay();
	}
}

void AActor::EndPlay()
{
	if (!bIsBeginPlay) return;

	for (const auto& Child : ChildrenActors)
	{
		Child->EndPlay();
	}

	TickManager::GetInstance().RemoveActor(this);

	if (RootSceneComponent)
	{
		RootSceneComponent->EndPlay();
		RootSceneComponent->OnDetach();
		RootSceneComponent = nullptr;
	}
}

void AActor::DoTick(const float deltaTime)
{
	if (GetIsPendingKill()) return;
	Tick(deltaTime);
}

void AActor::SetRootSceneComponent(std::unique_ptr<OSceneComponent> rootSceneComponent)
{
	if (!rootSceneComponent)
	{
		return;
	}

	RootSceneComponent = std::move(rootSceneComponent);
	RootSceneComponent->SetOwner(this);
	RootSceneComponent->OnAttach();
	if (bIsBeginPlay)
	{
		RootSceneComponent->BeginPlay();
	}
}
