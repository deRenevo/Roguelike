// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Actor/Actor.h"
#include "Core/Scene/Scene.h"

#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

struct FActorFactory
{
	/**
	 * @brief Creates a standalone @c AActor wrapped in a @c std::unique_ptr.
	 *
	 * @tparam T Actor type derived from @c AActor.
	 * @tparam Args Additional constructor argument types.
	 * @param otherArgs Arguments forwarded to @c T constructor.
	 * @return Owning @c std::unique_ptr to the created actor.
	 */

	template <typename T, typename... Args>
		requires std::derived_from<T, AActor> && std::constructible_from<T, Args...>
	static std::unique_ptr<T> MakeActor(Args&&... otherArgs)
	{
		return std::make_unique<T>(std::forward<Args>(otherArgs)...);
	}

	/**
	 * @brief Spawns an @c AActor and transfers its ownership to @p owner.
	 *
	 * @tparam T Actor type derived from @c AActor.
	 * @tparam Args Additional constructor argument types.
	 * @param owner Owning @c AActor instance.
	 * @param otherArgs Arguments forwarded to @c T constructor.
	 * @return Non-owning pointer to the spawned actor.
	 */

	template <typename T, typename... Args>
		requires std::derived_from<T, AActor> && std::constructible_from<T, Args...>
	static T* SpawnActor(AActor* owner, Args&&... otherArgs)
	{
		auto Actor = std::make_unique<T>(std::forward<Args>(otherArgs)...);
		T* RawActor = Actor.get();
		owner->AddSubActor(std::move(Actor));
		return RawActor;
	}

	/**
	 * @brief Spawns an @c AActor and transfers its ownership to @p owner.
	 *
	 * @tparam T Actor type derived from @c AActor.
	 * @tparam Args Additional constructor argument types.
	 * @param owner Owning @c OScene instance.
	 * @param otherArgs Arguments forwarded to @c T constructor.
	 * @return Non owning pointer to the spawned actor.
	 */

	template <typename T, typename... Args>
		requires std::derived_from<T, AActor> && std::constructible_from<T, Args...>
	static T* SpawnActor(OScene* owner, Args&&... otherArgs)
	{
		auto Actor = std::make_unique<T>(std::forward<Args>(otherArgs)...);
		T* RawActor = Actor.get();
		owner->AddActorToScene(std::move(Actor));
		return RawActor;
	}

	/**
	* @brief Compile time diagnostic fallback for invalid @c MakeActor calls with return owner.
	 * @note Triggers readable @c static_assert errors if @p T or constructor arguments do not meet requirements.
	 */

	template <typename T, typename... Args>
	static std::unique_ptr<T> MakeActor(Args&&...)
	{
		static_assert(std::is_base_of_v<AActor, T>, "T must derive from AActor");
		static_assert(std::is_constructible_v<T, Args...>, "T is not constructible with given arguments");
		return nullptr;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnActor calls with @c AActor owner.
	 * @note Triggers readable @c static_assert errors if @p T or constructor arguments do not meet requirements.
	 */

	template <typename T, typename... Args>
	static T* SpawnActor(AActor*, Args&&...)
	{
		static_assert(std::is_base_of_v<AActor, T>, "T must derive from AActor");
		static_assert(std::is_constructible_v<T, Args...>, "T is not constructible with given arguments");
		return nullptr;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnActor calls with @c OScene owner.
	 * @note Triggers readable @c static_assert errors if @p T or constructor arguments do not meet requirements.
	 */

	template <typename T, typename... Args>
	static T* SpawnActor(OScene*, Args&&...)
	{
		static_assert(std::is_base_of_v<AActor, T>, "T must derive from AActor");
		static_assert(std::is_constructible_v<T, Args...>, "T is not constructible with given arguments");
		return nullptr;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnActor calls with @c nullptr_t owner.
	 * @note Triggers readable @c static_assert errors if @p owner is nullptr type.
	 */

	template <typename T, typename... Args>
	static T* SpawnActor(std::nullptr_t, Args&&...)
	{
		static_assert(true, "Owner is nullptr type arg");
		return nullptr;
	}
};
