// Copyright deRenevo. All rights reserved.

#pragma once

#if  defined(GAME_BUILD)
  #include "GameBuildConfig.h"
#elif defined(ENGINE_BUILD)
  #include "EngineBuildConfig.h"
#endif

#include "Core/Log/Log.h"

/**
 * @brief Declares a custom log category struct inheriting from @c FLogCategoryBase
 *
 * Uses the default @c FLogCategoryBase::Log implementation without overriding it
 *
 * @param logName Identifier name for the generated log category struct
 */

#define PRIVATE_DECLARE_LOG_CATEGORY_EXTERN(logName)\
	struct F##logName : protected FLogCategoryBase\
	{\
		constexpr F##logName() : FLogCategoryBase(#logName){}\
		~F##logName() = default;\
		\
		template <ELogType LogType, typename... Args>\
		void Log(std::string_view string, Args&&... args)\
		{\
			LogBase<LogType>(string, std::forward<Args>(args)...);\
			LogAction<LogType>();\
		}\
	};\
	extern F##logName logName;

/**
 * @brief Log with custom fn @c Log after @c FLogCategoryBase::Log
 * 
 * Uses the default @c FLogCategoryBase::Log implementation and add custom block code after calling parent @c FLogCategoryBase::Log
 * 
 * @param logName Name of the log category
 * @param ... implementationCode Custom implementation block code after @c FLogCategoryBase::Log
 */

#define PRIVATE_DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, ...)\
	struct F##logName : protected FLogCategoryBase\
	{\
		constexpr F##logName() : FLogCategoryBase(#logName){}\
		~F##logName() = default;\
		\
		template <ELogType LogType, typename... Args>\
		void Log(std::string_view string, Args&&... args)\
		{\
			LogBase<LogType>(string, std::forward<Args>(args)...);\
			__VA_ARGS__\
			LogAction<LogType>();\
		}\
	};\
	extern F##logName logName;

/**
 * @brief Log with custom fn @c Log
 * 
 * Wholly override fn @c Log not calling parent fn @c FLogCategoryBase::Log
 * 
 * @param logName Name of the log category
 * @param ... implementationCode Custom implementation block code for @c Log
 */

#define PRIVATE_DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, ...)\
	struct F##logName : protected FLogCategoryBase\
	{\
		constexpr F##logName() : FLogCategoryBase(#logName){}\
		~F##logName() = default;\
		\
		template <ELogType LogType, typename... Args>\
		void Log(std::string_view string, Args&&... args)\
		{\
			LogBase<LogType>(string, std::forward<Args>(args)...);\
			__VA_ARGS__\
		}\
	};\
	extern F##logName logName;

#define PRIVATE_DEFINE_LOG_CATEGORY(logName)\
F##logName logName = F##logName();

#define PRIVATE_LOG(logName, logType, logMessage, ...)\
logName.Log<logType>(logMessage __VA_OPT__(,) __VA_ARGS__);

#if defined(IS_GAME_LOG)
	#define GAME_DECLARE_LOG_CATEGORY_EXTERN(logName)\
		PRIVATE_DECLARE_LOG_CATEGORY_EXTERN(logName)

	#define GAME_DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, ...)\
		PRIVATE_DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, __VA_ARGS__)

	#define GAME_DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, ...)\
		PRIVATE_DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, __VA_ARGS__)

	#define GAME_DEFINE_LOG_CATEGORY(logName)\
		PRIVATE_DEFINE_LOG_CATEGORY(logName)

	#define GAME_LOG(logName, logType, logText, ...)\
		PRIVATE_LOG(logName, logType, logText __VA_OPT__(,) __VA_ARGS__)

#else
	#define GAME_DECLARE_LOG_CATEGORY_EXTERN(logName)

	#define GAME_DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, ...)

	#define GAME_DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, ...)

	#define GAME_DEFINE_LOG_CATEGORY(logName)

	#define GAME_LOG(logName, logType, logText, ...)

#endif

#if defined(IS_ENGINE_LOG)
	#define ENGINE_DECLARE_LOG_CATEGORY_EXTERN(logName)\
		PRIVATE_DECLARE_LOG_CATEGORY_EXTERN(logName)
	
	#define ENGINE_DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, ...)\
		PRIVATE_DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, __VA_ARGS__)

	#define ENGINE_DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, ...)\
		PRIVATE_DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, __VA_ARGS__)
	
	#define ENGINE_DEFINE_LOG_CATEGORY(logName)\
		PRIVATE_DEFINE_LOG_CATEGORY(logName)

	#define ENGINE_LOG(logName, logType, logText, ...)\
		PRIVATE_LOG(logName, logType, logText __VA_OPT__(,) __VA_ARGS__)

#else
	#define ENGINE_DECLARE_LOG_CATEGORY_EXTERN(logName)

	#define ENGINE_DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, ...)

	#define ENGINE_DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, ...)

	#define ENGINE_DEFINE_LOG_CATEGORY(logName)

	#define ENGINE_LOG(logName, logType, logText, ...)

#endif

#if defined(ENGINE_BUILD) && defined(IS_ENGINE_LOG)
	#define DECLARE_LOG_CATEGORY_EXTERN(logName)\
		PRIVATE_DECLARE_LOG_CATEGORY_EXTERN(logName)

	#define DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, ...)\
		PRIVATE_DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, __VA_ARGS__)

	#define DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, ...)\
		PRIVATE_DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, __VA_ARGS__)

	#define DEFINE_LOG_CATEGORY(logName)\
		PRIVATE_DEFINE_LOG_CATEGORY(logName)

	#define LOG(logName, logType, logText, ...)\
		PRIVATE_LOG(logName, logType, logText __VA_OPT__(,) __VA_ARGS__)

#elif defined(GAME_BUILD) && defined(IS_GAME_LOG)
	#define DECLARE_LOG_CATEGORY_EXTERN(logName)\
		PRIVATE_DECLARE_LOG_CATEGORY_EXTERN(logName)

	#define DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, ...)\
		PRIVATE_DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, __VA_ARGS__)

	#define DEFINE_LOG_CATEGORY(logName)\
		PRIVATE_DEFINE_LOG_CATEGORY(logName)

	#define DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, ...)\
		PRIVATE_DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, __VA_ARGS__)

	#define LOG(logName, logType, logText, ...)\
		PRIVATE_LOG(logName, logType, logText __VA_OPT__(,) __VA_ARGS__)

#else
	#define DECLARE_LOG_CATEGORY_EXTERN(logName)

	#define DECLARE_LOG_CATEGORY_CUSTOM_EXTERN(logName, ...)

	#define DECLARE_LOG_CATEGORY_OVERRIDE_EXTERN(logName, ...)

	#define DEFINE_LOG_CATEGORY(logName)

	#define LOG(logName, logType, logText, ...)

#endif
