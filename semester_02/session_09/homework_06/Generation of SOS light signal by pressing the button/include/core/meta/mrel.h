/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief [meta.rel]
 *
 */

#ifndef MREL_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define MREL_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <mcat.h>


namespace core {

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template <typename T, typename U>
		struct is_same : false_type {};

		template <typename T>
		struct is_same<T, T> : true_type {};

		//template <typename T, typename U> struct is_same { static constexpr bool value{}; };
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Содержит результат проверки, являются ли два типа одинаковыми.
	 *
	 * Это может быть полезно для создания шаблонов, которые требуют проверки
	 * типов на этапе компиляции, например, для создания условных конструкций
	 * или для обеспечения безопасности типов в шаблонных функциях и классах.
	 *
	 * @tparam T первый тип для сравнения
	 * @tparam U второй тип для сравнения
	 */
	template <typename T, typename U>
	inline constexpr bool is_same_v = helper::is_same<T, U>::value;

} /// !namespace core

#endif /// !defined(MREL_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

