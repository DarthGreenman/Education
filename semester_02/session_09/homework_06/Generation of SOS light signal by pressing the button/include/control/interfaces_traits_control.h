/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef INTERFACES_TRAITS_CONTROL_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define INTERFACES_TRAITS_CONTROL_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <mcat.h>
#include <mselect.h>
#include <mtrans.h>

namespace control {

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/// Специализация для типов, не содержащих void invoke().
		template<typename T, typename = void>
		struct has_invoke : core::false_type {};

		/// Специализация для типов, содержащих void invoke().
		template<typename T> 
		struct has_invoke<T, core::void_t<decltype(core::declval<T>().invoke())>> : core::true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Проверяет наличие метода void invoke().
	 * @tparam T тип объекта
	 * @return   true, если тип предоставляет метод,
	 *           иначе false
	 */
	template<typename T>
	inline constexpr bool has_invoke_v = helper::has_invoke<T>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/// Специализация для типов, не содержащих void start().
		template<typename T, typename = void>
		struct has_start : core::false_type {};

		/// Специализация для типов, содержащих void start().
		template<typename T> 
		struct has_start<T, core::void_t<decltype(T::start())>> : core::true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Проверяет наличие метода void start().
	 * @tparam T тип объекта
	 * @return   true, если тип предоставляет метод,
	 *           иначе false
	 */
	template<typename T>
	inline constexpr bool has_start_v = helper::has_start<T>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/// Специализация для типов, не содержащих bool is_tick().
		template<typename T, typename = void>
		struct has_is_tick : core::false_type {};

		/// Специализация для типов, содержащих bool is_tick().
		template<typename T>
		struct has_is_tick<T, core::void_t<decltype(T::is_tick())>> : 
			core::bool_constant<core::is_same_v<decltype(T::is_tick()), bool>> {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Проверяет наличие метода bool is_tick().
	 * @tparam T тип объекта
	 * @return   true, если тип предоставляет метод,
	 *           иначе false
	 */
	template<typename T>
	inline constexpr bool has_is_tick_v = helper::has_is_tick<T>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/// Специализация для типов, не содержащих uint32_t now().
		template<typename T, typename = void>
		struct has_now : core::false_type {};

		/// Специализация для типов, содержащих uint32_t now().
		template<typename T>
		struct has_now<T, core::void_t<decltype(T::now())>> : 
			core::bool_constant<core::is_same_v<decltype(T::now()), uint32_t>> {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Проверяет наличие метода uint32_t now().
	 * @tparam T тип объекта
	 * @return   true, если тип предоставляет метод,
	 *           иначе false
	 */
	template<typename T>
	inline constexpr bool has_now_v = helper::has_now<T>::value;

} /// !namespace core

#endif /// !defined(INTERFACES_TRAITS_CONTROL_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)