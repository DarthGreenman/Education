/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * brief
 *
 */

#ifndef INTERFACES_TRAITS_DEVICES_H_THE_COMPONENT_LIBRARY_PROJECT
#define INTERFACES_TRAITS_DEVICES_H_THE_COMPONENT_LIBRARY_PROJECT

#include <mcat.h>
#include <mselect.h>
#include <mtrans.h>


namespace uno {

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/// Специализация для типов, не содержащих void on().
		template<typename T, typename = void>
		struct has_on : core::false_type {};

		/// Специализация для типов, содержащих void on().
		template<typename T> 
		struct has_on<T, core::void_t<decltype(core::declval<T>().on())>> : core::true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Проверяет наличие метода void on().
	 * @tparam T тип объекта
	 * @return   true, если тип предоставляет метод,
	 *           иначе false
	 */
	template<typename T>
	inline constexpr bool has_on_v = helper::has_on<T>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/// Специализация для типов, не содержащих void off().
		template<typename T, typename = void>
		struct has_off : core::false_type {};

		/// Специализация для типов, содержащих void off().
		template<typename T> 
		struct has_off<T, core::void_t<decltype(core::declval<T>().off())>> : core::true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Проверяет наличие метода void off().
	 * @tparam T тип объекта
	 * @return   true, если тип предоставляет метод,
	 *           иначе false
	 */
	template<typename T>
	inline constexpr bool has_off_v = helper::has_off<T>::value;


} /// !namespace uno

#endif // !defined(INTERFACES_TRAITS_DEVICES_H_THE_COMPONENT_LIBRARY_PROJECT)

