/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * brief
 *
 */

#ifndef HAS_MATH_H_THE_COMPONENT_LIBRARY_PROJECT
#define HAS_MATH_H_THE_COMPONENT_LIBRARY_PROJECT

#include <mcat.h>
#include <mrel.h>
#include <mselect.h>
#include <mtrans.h>
#include <mhas.h>

namespace math {
	HAS_MEMBER_STATIC(mantissa, mantissa);     /**< Проверяет наличие публичного статического поля mantissa. */
	HAS_MEMBER_STATIC(exponent, exponent);     /**< Проверяет наличие публичного статического поля exponent. */
	HAS_MEMBER_STATIC(antecedent, antecedent); /**< Проверяет наличие публичного статического поля antecedent. */
	HAS_MEMBER_STATIC(consequent, consequent); /**< Проверяет наличие публичного статического поля consequent. */


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/// Специализация для типов, не содержащих update(U) с возвращаемым типом R.
		template<typename T, typename U, typename R, typename = void>
		struct has_update : core::false_type {};

		/// Специализация для типов, содержащих update(U) с возвращаемым типом R.
		template<typename T, typename U, typename R> struct has_update<
			T, U, R, core::void_t<decltype(core::declval<T>().update(core::declval<U>()))>
		>
		: core::bool_constant<core::is_same_v<
			decltype(core::declval<T>().update(core::declval<U>())), R>>{};

		/// Специализация для типов, не содержащих value() с возвращаемым типом typename T::value_type.
		template<typename T, typename = void>
		struct has_value : core::false_type {};

		/// Специализация для типов, содержащих value() с возвращаемым типом typename T::value_type.
		template<typename T> struct has_value<T, core::void_t<decltype(core::declval<const T&>().value())>>
		: core::bool_constant<core::is_same_v<
			decltype(core::declval<const T&>().value()), typename T::value_type>>{};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Проверяет, является ли тип T трансформирующим вычислительным
	 * узлом для входного типа U.
	 * @tparam T тип вычислительного узла
	 * @tparam U тип входного сигнала
	 * @return   true, если тип T является трансформирующим вычислительным
	 *           узлом для входного типа U, иначе false
	 */
	template<typename T, typename U>
	inline constexpr bool is_transform_v = helper::has_update<T, U, void>::value&&
		helper::has_value<T>::value;

	/**
	 * @brief Проверяет, является ли тип T детектором для входного типа U.
	 * @tparam T тип вычислительного узла
	 * @tparam U тип входного сигнала
	 * @return   true, если тип T является детектором для входного типа U,
	 *           иначе false
	 */
	template<typename T, typename U>
	inline constexpr bool is_detector_v = helper::has_update<T, U, bool>::value&&
		helper::has_value<T>::value;


} /// !namespace math

#endif // !defined(HAS_MATH_H_THE_COMPONENT_LIBRARY_PROJECT)

