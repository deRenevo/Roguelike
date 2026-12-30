// Copyright deRenevo. All rights reserved.

#pragma once

#include <format>
#include <string_view>

enum class ELogType
{
	ELog,
	EWarning,
	EError,
	EFatal
};

/*template<typename T> // T = LogName
	requires(std::is_convertible<T, std::string_view>())*/ // mb then making so but not now
struct FLogCategoryBase
{
	constexpr explicit FLogCategoryBase(const std::string_view name) noexcept  : Name(name)
	{
	}

	~FLogCategoryBase() = default;

protected:
	std::string_view Name;

	template <ELogType LogType, typename... Args>
	void LogBase(const std::string_view& string, Args&&... args)
	{
		PrintfLog(std::format("{}[{}]: {}\033[0m\n", GetColor<LogType>(), Name, std::vformat(string, std::make_format_args(args...))));
	}

	template <const ELogType LogType>
	static consteval std::string_view GetColor()
	{
		if constexpr (LogType == ELogType::ELog)
		{
			return "\033[37mLOG\t";
		}
		else if constexpr (LogType == ELogType::EWarning)
		{
			return "\033[33mWARNING\t";
		}
		else if constexpr (LogType == ELogType::EError)
		{
			return "\033[31mERROR\t";
		}
		else if constexpr (LogType == ELogType::EFatal)
		{
			return "\033[1;31mFATAL\t";
		}
		else
		{
			return "\033[1;31mLOG_ERROR\t";
		}
	}

	template <const ELogType Type>
	static void LogAction()
	{
		if constexpr (Type == ELogType::EFatal)
		{
			std::fflush(stdout);
			std::abort();
		}
	}

	static void PrintfLog(const std::string& string)
	{
		std::fwrite(string.data(), 1, string.size(), stdout);

	}
};
