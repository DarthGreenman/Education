/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * brief
 *
 */

#ifndef INTERFACES_TRAITS_CORE_H_THE_COMPONENT_LIBRARY_PROJECT
#define INTERFACES_TRAITS_CORE_H_THE_COMPONENT_LIBRARY_PROJECT

#include <mcat.h>
#include <mselect.h>
#include <mtrans.h>


namespace core {

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/// Специализация для типов, не содержащих публичное поле first.
		template<typename T, typename = void>
		struct has_first : core::false_type {};

		/// Специализация для типов, содержащих публичное поле first.
		template<typename T> 
		struct has_first<T, core::void_t<decltype(core::declval<T>().first)>> : core::true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Проверяет наличие публичного поля first.
	 * @tparam T тип объекта
	 * @return   true, если тип предоставляет публичное поле,
	 *           иначе false
	 */
	template<typename T>
	inline constexpr bool has_first_v = helper::has_first<T>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/// Специализация для типов, не содержащих публичное поле second.
		template<typename T, typename = void>
		struct has_second : core::false_type {};

		/// Специализация для типов, содержащих публичное поле second.
		template<typename T>
		struct has_second<T, core::void_t<decltype(core::declval<T>().second)>> : core::true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Проверяет наличие публичного поля second.
	 * @tparam T тип объекта
	 * @return   true, если тип предоставляет публичное поле,
	 *           иначе false
	 */
	template<typename T>
	inline constexpr bool has_second_v = helper::has_second<T>::value;



} /// !namespace core

#endif // !defined(INTERFACES_TRAITS_CORE_H_THE_COMPONENT_LIBRARY_PROJECT)

