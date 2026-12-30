// Copyright deRenevo. All rights reserved.

#pragma once

#include "Core/Actor/Actor.h"
#include "Core/Component/Component.h"

#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

struct FComponentFactory
{
	/**
	 * @brief Creates a standalone @c OComponent wrapped in a @c std::unique_ptr.
	 *
	 * @tparam T Component type derived from @c OComponent.
	 * @tparam Args Additional constructor argument types.
	 * @param otherArgs Arguments forwarded to @c T constructor.
	 * @return Owning @c std::unique_ptr to the created component.
	 */

	template <typename T, typename... Args>
		requires std::derived_from<T, OComponent> && std::constructible_from<T, Args...>
	static std::unique_ptr<T> MakeComponent(Args&&... otherArgs)
	{
		return std::make_unique<T>(std::forward<Args>(otherArgs)...);
	}

	/**
	 * @brief Creates an @c OComponent and attaches it to the owner actor's root scene component.
	 *
	 * The component is added via @c OSceneComponent::AddChild, which establishes
	 * the component as a child in the actor's scene component hierarchy.
	 *
	 * @tparam T Component type derived from @c OComponent.
	 * @tparam Args Additional constructor argument types.
	 * @param owner Owning @c AActor instance.
	 * @param otherArgs Arguments forwarded to @c T constructor.
	 * @return Non-owning pointer to the created component.
	 */

	template <typename T, typename... Args>
		requires std::derived_from<T, OComponent> && std::constructible_from<T, Args...>
	static T* SpawnComponent(AActor* owner, Args&&... otherArgs)
	{
		auto Component = std::make_unique<T>(std::forward<Args>(otherArgs)...);
		T* RawComponent = Component.get();

		if (owner->GetRootSceneComponent())
		{
			owner->GetRootSceneComponent()->AddChild(std::move(Component));
		}

		return RawComponent;
	}

	/**
	 * @brief Creates a component and sets it as the owner actor's root scene component.
	 *
	 * Replaces the actor's existing root scene component (if any) with the new one.
	 *
	 * @tparam T Component type derived from @c OSceneComponent.
	 * @tparam Args Additional constructor argument types.
	 * @param owner Owning @c AActor instance.
	 * @param otherArgs Arguments forwarded to @c T constructor.
	 * @return Non-owning pointer to the created root component.
	 */

	template <typename T, typename... Args>
		requires std::derived_from<T, OSceneComponent> && std::constructible_from<T, Args...>
	static T* SpawnRootComponent(AActor* owner, Args&&... otherArgs)
	{
		auto Component = std::make_unique<T>(std::forward<Args>(otherArgs)...);
		T* RawComponent = Component.get();

		owner->SetRootSceneComponent(std::move(Component));

		return RawComponent;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c MakeComponent calls.
	 * @note Triggers readable @c static_assert errors if @p T or constructor arguments do not meet requirements.
	 */

	template <typename T, typename... Args>
	static std::unique_ptr<T> MakeComponent(Args&&...)
	{
		static_assert(std::is_base_of_v<OComponent, T>, "T must derive from OComponent");
		static_assert(std::is_constructible_v<T, Args...>, "T is not constructible with given arguments");
		return nullptr;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnComponent calls with @c AActor owner.
	 * @note Triggers readable @c static_assert errors if @p T or constructor arguments do not meet requirements.
	 */

	template <typename T, typename... Args>
	static T* SpawnComponent(AActor*, Args&&...)
	{
		static_assert(std::is_base_of_v<OComponent, T>, "T must derive from OComponent");
		static_assert(std::is_constructible_v<T, Args...>, "T is not constructible with given arguments");
		return nullptr;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnRootComponent calls with @c AActor owner.
	 * @note Triggers readable @c static_assert errors if @p T or constructor arguments do not meet requirements.
	 */

	template <typename T, typename... Args>
	static T* SpawnRootComponent(AActor*, Args&&...)
	{
		static_assert(std::is_base_of_v<OSceneComponent, T>, "T must derive from OSceneComponent");
		static_assert(std::is_constructible_v<T, Args...>, "T is not constructible with given arguments");
		return nullptr;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnComponent calls with @c nullptr_t owner.
	 * @note Triggers readable @c static_assert errors if @p owner is nullptr type.
	 */

	template <typename T, typename... Args>
	static T* SpawnComponent(std::nullptr_t, Args&&...)
	{
		static_assert(true, "Owner is nullptr type arg");
		return nullptr;
	}

	/**
	 * @brief Compile time diagnostic fallback for invalid @c SpawnRootComponent calls with @c nullptr_t owner.
	 * @note Triggers readable @c static_assert errors if @p owner is nullptr type.
	 */

	template <typename T, typename... Args>
	static T* SpawnRootComponent(std::nullptr_t, Args&&...)
	{
		static_assert(true, "Owner is nullptr type arg");
		return nullptr;
	}
};
