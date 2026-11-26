// Copyright deRenevo. All rights reserved.

#include "Core/Manager/RenderManager.h"

#include "Core/Component/RenderComponent.h"
#include "Core/HUD/HUD.h"
#include "Core/Render/RenderLayer.h"

#include <algorithm>

void RenderManager::Ini()
{
	{
		std::unique_ptr<RRenderLayer> RenderLayer = std::make_unique<RRenderLayer>();
		AddLayer(std::move(RenderLayer), 64); // Bose layer with not sort (for static floor)
	}

	{
		std::unique_ptr<RRenderLayer> RenderLayer = std::make_unique<RRenderLayer>();
		RenderLayer->SetIsSortEveryFrame(true);
		AddLayer(std::move(RenderLayer), 128); // Base layer with sort every frame for base actor (Pawn, build, environment)
	}

}

void RenderManager::Render(const FBox2D& cameraViewBox) const
{
	for (const auto& Layer : AllRenderLayers)
	{
		if (Layer == nullptr)
		{
			continue;
		}
		Layer->Render(cameraViewBox);
	}
}

void RenderManager::AddLayer(std::unique_ptr<RRenderLayer> renderLayer, uint8 layerIndex)
{
	if (renderLayer == nullptr)
	{
		return;
	}

	if (renderLayer->GetIsActiveRenderLayer())
	{
		return;
	}

	if (layerIndex > 256)
	{
		return;
	}

	if (AllRenderLayers[layerIndex] != nullptr)
	{
		return;
	}

	AllRenderLayers[layerIndex] = std::move(renderLayer);

	const auto It = std::ranges::lower_bound(ActiveRenderLayers, AllRenderLayers[layerIndex].get(),
		[](const RRenderLayer* layerA, const RRenderLayer* layerB)
		{
			return layerA->GetRenderLayerIndex() < layerB->GetRenderLayerIndex();
		});

	ActiveRenderLayers.insert(It, AllRenderLayers[layerIndex].get());
	AllRenderLayers[layerIndex]->SetRenderLayerIndex(layerIndex);
	AllRenderLayers[layerIndex]->SetIsActiveRenderLayer(true);
}

void RenderManager::RemoveLayer(RRenderLayer* renderLayer)
{
	if (renderLayer == nullptr)
	{
		return;
	}

	if (!renderLayer->GetIsActiveRenderLayer())
	{
		return;
	}

	uint8 LayerIndex = renderLayer->GetRenderLayerIndex();

	if (AllRenderLayers[LayerIndex] == nullptr)
	{
		return;
	}

	if (AllRenderLayers[LayerIndex].get() != renderLayer)
	{
		return;
	}

	std::erase_if(ActiveRenderLayers, [renderLayer](const RRenderLayer* a)
	{
		return renderLayer == a;
	});
	AllRenderLayers[LayerIndex].reset();
}

void RenderManager::AddComponent(ORenderComponent* component, const uint8 layer)
{
	if (!component)
	{
		return;
	}

	if (AllRenderLayers[layer] == nullptr)
	{
		if (AllRenderLayers[64] != nullptr)
		{
			AllRenderLayers[64]->AddComponent(component);
			return;
		}

		return;
	}

	AllRenderLayers[layer]->AddComponent(component);
}

void RenderManager::RemoveComponent(const ORenderComponent* component) const
{
	if (component == nullptr)
	{
		return;
	}

	if (AllRenderLayers[component->GetRenderLayer()] == nullptr)
	{
		return;
	}

	AllRenderLayers[component->GetRenderLayer()]->RemoveComponent(component);
}

void RenderManager::ClearAll() const
{
	for (auto& layer : AllRenderLayers)
	{
		if (layer)
		{
			layer->ClearAll();
		}
	}
}
