// Copyright deRenevo. All rights reserved.

#pragma once

#include "EngineBuildConfig.h"
#include "Core/Log/LogMacros.h"

#include <memory>

class OScene;

class OEngine
{
	bool bIsRunning = false;
	std::unique_ptr<OScene> LoadThenScene = nullptr;

protected:
	virtual void Run();

public:
	OEngine();
	virtual ~OEngine() = default;

	OEngine(const OEngine&) = delete;
	OEngine& operator=(const OEngine&) = delete;
	OEngine(OEngine&) = delete;
	OEngine& operator=(OEngine&&) = delete;

	static OEngine& GetInstance();

	virtual void Ini(std::unique_ptr<OScene> scene, const std::string& projectName = DEFAULT_PROJECT_NAME);

	virtual void Stop();

	void LoadScene(std::unique_ptr<OScene> scene);
};
