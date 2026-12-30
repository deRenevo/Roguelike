// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Component/SceneComponent.h"

class ORenderComponent : public OSceneComponent
{
	FVector2D RenderAlignment = FVector2D::ZeroVector;
	float DepthKey = 0.f; // for z-buffer 
	bool bIsVisible = true;
	u32 RegistryRenderIndex = UINT32_MAX; // for fast earth from draw manager.
	u32 RenderLayerIndex = 64; // default layer is floor tile

public:
	ORenderComponent();
	explicit ORenderComponent(const std::string& name);
	explicit ORenderComponent(u8 renderLayer);
	ORenderComponent(u8 renderLayer, const std::string& name);
	ORenderComponent(u8 renderLayer, const FVector2D& location);
	ORenderComponent(u8 renderLayer, const FVector2D& location, const std::string& name);

	virtual ~ORenderComponent() override;

	virtual void Render(const FBox2D& cameraViewBox) = 0;
	virtual void OnAttach() override;
	virtual void OnDetach() override;

	//Setters
	void SetDepthKey(const float depthKey)
	{
		DepthKey = depthKey;
	}

	void SetVisible(const bool visible)
	{
		bIsVisible = visible;
	}

	void SetRenderAlignment(const FVector2D& renderAlignment)
	{
		RenderAlignment = renderAlignment;
	}

	void SetRegistryRenderIndex(const u32 index)
	{
		RegistryRenderIndex = index;
	}

	void SetRenderLayer(const u8 renderLayer)
	{
		RenderLayerIndex = renderLayer;
	}

	//getters
	virtual FBox2D GetWorldBox() = 0;

	float GetDepthKey() const
	{
		return DepthKey;
	}

	bool GetVisible() const
	{
		return bIsVisible;
	}

	FVector2D GetRenderAlignment() const
	{
		return RenderAlignment;
	}

	u32 GetRegistryRenderIndex() const
	{
		return RegistryRenderIndex;
	}

	u8 GetRenderLayer() const
	{
		return RenderLayerIndex;
	}
};
