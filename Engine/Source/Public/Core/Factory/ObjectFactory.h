// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Actor/Actor.h"
#include "Core/Object/Object.h"
#include "Core/Scene/Scene.h"

#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

struct FObjectFactory
{
	/**
	 * @brief Creates a standalone @c OObject (non actor) wrapped in a @c std::unique_ptr.
	 *
	 * @tparam T Object type derived from @c OObject (excluding @c AActor).
	 * @tparam Args Additional constructor argument types.
	 * @param otherArgs Arguments forwarded to @c T constructor.
	 * @return Owning @c std::unique_ptr to the created object.
	 */

	template <typename T, typename... Args>
		requires std::derived_from<T, OObject> && (!std::derived_from<T, AActor>) && std::constructible_from<T, Args...>
	static std::unique_ptr<T> MakeDefaultObject(Args&&... otherArgs)
	{
		return std::make_unique<T>(std::forward<Args>(otherArgs)...);
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c MakeDefaultObject calls.
	 * @note Triggers readable @c static_assert errors if @p T or constructor arguments do not meet requirements.
	 */

	template <typename T, typename... Args>
	static std::unique_ptr<T> MakeDefaultObject(Args&&...)
	{
		static_assert(std::is_base_of_v<OObject, T>, "T must derive from OObject");
		static_assert(!std::is_base_of_v<AActor, T>, "T must not derive from AActor");
		static_assert(std::is_constructible_v<T, Args...>, "T is not constructible with given arguments");
		return nullptr;
	}

	/**
	 * @brief Spawns an @c OObject (non-actor) and transfers its ownership to @p owner.
	 *
	 * @tparam T Object type derived from @c OObject (excluding @c AActor).
	 * @tparam Args Additional constructor argument types.
	 * @param owner Owning @c AActor instance.
	 * @param otherArgs Arguments forwarded to @c T constructor.
	 * @return Non-owning pointer to the spawned object.
	 */

	template <typename T, typename... Args>
		requires std::derived_from<T, OObject> && (!std::derived_from<T, AActor>) && std::constructible_from<T, Args...>
	static T* SpawnDefaultObject(AActor* owner, Args&&... otherArgs)
	{
		auto Object = std::make_unique<T>(std::forward<Args>(otherArgs)...);
		T* RawObject = Object.get();
		owner->AddSubObject(std::move(Object));
		return RawObject;
	}

	/**
	 * @brief Spawns an @c OObject (non-actor) and transfers its ownership to @p owner.
	 *
	 * @tparam T Object type derived from @c OObject (excluding @c AActor).
	 * @tparam Args Additional constructor argument types.
	 * @param owner Owning @c OScene instance.
	 * @param otherArgs Arguments forwarded to @c T constructor.
	 * @return Non owning pointer to the spawned object.
	 */

	template <typename T, typename... Args>
		requires std::derived_from<T, OObject> && (!std::derived_from<T, AActor>) && std::constructible_from<T, Args...>
	static T* SpawnDefaultObject(OScene* owner, Args&&... otherArgs)
	{
		std::unique_ptr<T> Object = std::make_unique<T>(std::forward<Args>(otherArgs)...);
		T* RawObject = Object.get();
		owner->AddObjectToScene(std::move(Object));
		return RawObject;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnDefaultObject calls with @c AActor owner.
	 * @note Triggers readable @c static_assert errors if @p T or constructor arguments do not meet requirements.
	 */

	template <typename T, typename... Args>
	static T* SpawnDefaultObject(AActor*, Args&&...)
	{
		static_assert(std::is_base_of_v<OObject, T>, "T must derive from OObject");
		static_assert(!std::is_base_of_v<AActor, T>, "T must not derive from AActor");
		static_assert(std::is_constructible_v<T, Args...>, "T is not constructible with given arguments");
		return nullptr;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnDefaultObject calls with @c OScene owner.
	 * @note Triggers readable @c static_assert errors if @p T or constructor arguments do not meet requirements.
	 */

	template <typename T, typename... Args>
	static T* SpawnDefaultObject(OScene*, Args&&...)
	{
		static_assert(std::is_base_of_v<OObject, T>, "T must derive from OObject");
		static_assert(!std::is_base_of_v<AActor, T>, "T must not derive from AActor");
		static_assert(std::is_constructible_v<T, Args...>, "T is not constructible with given arguments");
		return nullptr;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnDefaultObject calls with @c nullptr_t owner.
	 * @note Triggers readable @c static_assert errors if @p owner is nullptr type.
	 */

	template <typename T, typename... Args>
	static T* SpawnDefaultObject(std::nullptr_t, Args&&...)
	{
		static_assert(true, "Owner is nullptr type arg");
		return nullptr;
	}
};
