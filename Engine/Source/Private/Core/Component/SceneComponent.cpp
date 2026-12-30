// Copyright deRenevo. All rights reserved.

#include "Core/Component/SceneComponent.h"

#include "Core/Manager/TickManager.h"

OSceneComponent::OSceneComponent() : OSceneComponent(nullptr, {0, 0}, "SceneComponent")
{

}

OSceneComponent::OSceneComponent(const std::string& name) : OSceneComponent(nullptr, {0, 0}, name)
{

}

OSceneComponent::OSceneComponent(AActor* owner) : OSceneComponent(owner, {0, 0}, "SceneComponent")
{
}

OSceneComponent::OSceneComponent(AActor* owner, const FVector2D& location) : OSceneComponent(owner, location, "SceneComponent")
{
}

OSceneComponent::OSceneComponent(const FVector2D& location, const std::string& name) : OSceneComponent(nullptr, location, name)
{

}

OSceneComponent::OSceneComponent(AActor* owner, const FVector2D& location, const std::string& name) : OComponent(owner, name), Location(location)
{
}

OSceneComponent::~OSceneComponent()
{
}

void OSceneComponent::Tick(const float deltaTime)
{
	OComponent::Tick(deltaTime);
}

void OSceneComponent::BeginPlay()
{
	OComponent::BeginPlay();
	
	for (const auto& Child : ChildrenComponent)
	{
		Child->BeginPlay();
	}
}

void OSceneComponent::EndPlay()
{
	OComponent::EndPlay();

	for (const auto& Child : ChildrenComponent)
	{
		Child->OnDetach();
		Child->EndPlay();
	}
}

void OSceneComponent::SetLocation(const FVector2D& location)
{
	Location = location;
}

void OSceneComponent::AddChild(std::unique_ptr<OComponent> child)
{
	if (!child)
	{
		return;
	}

	if (GetOwner())
	{
		child->SetOwner(GetOwner());
	}

	if (auto* Child = dynamic_cast<OSceneComponent*>(child.get()))
	{
		Child->SetParent(this);
	}
	child->OnAttach();
	ChildrenComponent.push_back(std::move(child));
}

void OSceneComponent::RemoveChild(OComponent* child)
{
	if (!child) return;

	const auto It = std::ranges::find_if(ChildrenComponent,
		[child](const std::unique_ptr<OComponent>& ptr)
		{
			return ptr.get() == child;
		});

	if (It != ChildrenComponent.end())
	{
		child->OnDetach();
		child->EndPlay();
		ChildrenComponent.erase(It);
	}
}
