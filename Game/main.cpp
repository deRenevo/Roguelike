// Copyright deRenevo. All rights reserved.
// Input point in project

#include "Core/Application/Engine.h"
#include "Scene/MenuScene.h"
#include "Core/Log/LogMacros.h"
#include "GameBuildConfig.h"

DECLARE_LOG_CATEGORY_EXTERN(GameLog)
DEFINE_LOG_CATEGORY(GameLog)

int main()
{
	LOG(GameLog, ELogType::ELog, "Hello {}!", "Roguelike")

	OEngine::GetInstance().Ini(std::make_unique<OMenuScene>(), PROJECT_NAME);
	return 0;
}
