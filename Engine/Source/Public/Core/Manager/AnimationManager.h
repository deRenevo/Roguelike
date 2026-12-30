// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Manager/TextureManager.h"
#include "Core/Math/Box2D.h"

struct FAnimationHandle
{
	u32 Index = UINT32_MAX;
	u32 Generation = 0;

	inline bool IsValid() const;
};

struct FAnimationClip
{
	FTextureHandle TextureHandle;
	u16 FrameWidth = 0;
	u16 FrameHeight = 0;
	u16 FrameCount = 0;

	FBox2D GetFrameBox(const u8 frameCount) const
	{
		return {static_cast<float>(frameCount * FrameWidth), 0.f, static_cast<float>(FrameHeight),
				static_cast<float>(FrameHeight)};
	}
};

struct FAnimationSlot
{
	std::unique_ptr<FAnimationClip> AnimationClip;
	u32 CountUsing = 0;
	u32 Generation = 0;
};

class AnimationManager
{
	std::vector<std::unique_ptr<FAnimationSlot>> AnimationSlots;
	std::vector<u32> FreeIndex;
	std::unordered_map<std::string, u32> AnimationMap; // Path to file and index the slot

public:
	FAnimationHandle LoadAnimation(const std::string& texturePath, u8 countFrame);
	FAnimationClip* ResolveAnimationClip(FAnimationHandle animationHandle) const;
	void UnloadAnimation(FAnimationHandle animationHandle);
	void ClearAnimationMap();

	bool IsHandleValid(const FAnimationHandle animationHandle) const
	{
		if (animationHandle.Index >= AnimationSlots.size())
		{
			return false;
		}

		return AnimationSlots[animationHandle.Index]->Generation == animationHandle.Generation;
	}

	//getters
	static AnimationManager& GetInstance()
	{
		static AnimationManager AM;
		return AM;
	}
};

bool FAnimationHandle::IsValid() const
{
	return AnimationManager::GetInstance().IsHandleValid(*this);
}
