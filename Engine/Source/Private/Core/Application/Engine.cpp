// Copyright deRenevo. All rights reserved.

#include "Core/Application/Engine.h"

#include "Core/Manager/SceneManager.h"
#include "Core/Manager/InputManager.h"
#include "Core/Manager/TaskQueueManager.h"
#include "Core/Manager/RenderManager.h"
#include "Core/Utility/Profiler.h"

OEngine::OEngine()
{
}

OEngine& OEngine::GetInstance()
{
	static OEngine Engine;
	return Engine;
}

void OEngine::Ini(std::unique_ptr<OScene> scene, const std::string& projectName)
{
	const i8 Monitor = GetCurrentMonitor();
	const u32 ScreenWidth = GetMonitorWidth(Monitor);
	const u32 ScreenHeight = GetMonitorHeight(Monitor);

	SetConfigFlags(FLAG_FULLSCREEN_MODE);
	InitWindow(ScreenWidth, ScreenHeight, projectName.c_str());
	SetTargetFPS(120); //then edit in settings
	SetExitKey(0);

	TaskQueueManager::GetInstance().Ini();
	RenderManager::GetInstance().Ini();
	SceneManager::GetInstance().LoadScene(std::move(scene));
	bIsRunning = true;
	Run();
}

void OEngine::Run()
{
	while (bIsRunning && !WindowShouldClose())
	{
		{
			RG_PROFILER_ZONE_NAMED("Main Tasks");
			TaskQueueManager::GetInstance().ProcessMainTasks();
		}
		const float DeltaTime = GetFrameTime();

		{
			RG_PROFILER_ZONE_NAMED("Input");
			InputManager::GetInstance().UpdateKeyInput();
		}

		{
			RG_PROFILER_ZONE_NAMED("Scene Tick");
			SceneManager::GetInstance().Tick(DeltaTime);
		}

		{
			RG_PROFILER_ZONE_NAMED("Render");
			BeginDrawing();
			ClearBackground(BLACK);

			{
				RG_PROFILER_ZONE_NAMED("Scene Draw");
				SceneManager::GetInstance().Draw();
			}

			EndDrawing();
		}

		if (LoadThenScene)
		{
			RG_PROFILER_ZONE_NAMED("Load Scene");
			SceneManager::GetInstance().LoadScene(std::move(LoadThenScene));
		}

		RG_PROFILER_FRAME();
	}
	SceneManager::GetInstance().Shutdown();
	TaskQueueManager::GetInstance().Shutdown();
	CloseWindow();
}

void OEngine::Stop()
{
	bIsRunning = false;
}

void OEngine::LoadScene(std::unique_ptr<OScene> scene)
{
	LoadThenScene = std::move(scene);
}