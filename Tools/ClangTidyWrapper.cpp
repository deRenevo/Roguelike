#include <bits/simd_details.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>

#if _WIN32

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>

#else

#include <cerrno>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#endif

namespace
{
	constexpr const char* RealTidy = "clang-tidy";

	void WriteLog(const std::string& command)
	{
		const auto ExePath = std::filesystem::current_path();
		const auto LogPath = ExePath / "clang-tidy-wrapper.log";

		std::ofstream Log(LogPath, std::ios::app);
		if (!Log) return;

		const auto Now = std::chrono::system_clock::now();
		const auto Time = std::chrono::system_clock::to_time_t(Now);

		std::tm T{};

#ifdef _WIN32

		localtime_s(&T, &Time);

#else

		localtime_r(&Time, &T);

#endif

		Log << '[' << std::put_time(&T, "%Y-%m-%d %H:%M:%S") << "] " << command << '\n';
	}

#ifdef _WIN32

	int Run(const std::vector<std::string>& args)
	{
		std::string Command = "\"" + std::string(RealTidy) + "\" --experimental-custom-checks";

		for (const auto& Arg : args)
			Command += " \"" + Arg + "\"";

		STARTUPINFOA Si{};
		Si.cb = sizeof(Si);

		PROCESS_INFORMATION Pi{};

		if (!CreateProcessA(nullptr, Command.data(), nullptr, nullptr, TRUE, 0, nullptr, nullptr, &Si, &Pi))
		{
			return 1;
		}

		WaitForSingleObject(Pi.hProcess, INFINITE);

		DWORD Code = 0;
		GetExitCodeProcess(Pi.hProcess, &Code);

		CloseHandle(Pi.hThread);
		CloseHandle(Pi.hProcess);

		return static_cast<int>(Code);
	}

#else

	int Run(const std::vector<std::string>& args)
	{
		const pid_t Pid = fork();

		if (Pid < 0) return 1;

		if (Pid == 0)
		{
			std::vector<std::string> Storage;
			Storage.emplace_back(RealTidy);
			Storage.emplace_back("--experimental-custom-checks");

			for (const auto& Arg : args)
				Storage.emplace_back(Arg);

			std::vector<char*> Argv;
			Argv.reserve(Storage.size() + 1);

			for (auto& Arg : Storage)
				Argv.push_back(Arg.data());

			Argv.push_back(nullptr);

			execvp(RealTidy, Argv.data());

			_exit(127);
		}

		int Status = 0;

		if (waitpid(Pid, &Status, 0) < 0) return 1;

		if (WIFEXITED(Status)) return WEXITSTATUS(Status);

		if (WIFSIGNALED(Status)) return 128 + WTERMSIG(Status);

		return 1;
	}

#endif
}

int main(const int argc, char* argv[])
{
	std::vector<std::string> Args;

	for (int i = 1; i < argc; i++)
		Args.emplace_back(argv[i]);

	std::string Command = RealTidy;
	Command += " --experimental-custom-checks";

	for (const std::string& Arg : Args)
		Command += " " + Arg;

	WriteLog(Command);

	return Run(Args);
}