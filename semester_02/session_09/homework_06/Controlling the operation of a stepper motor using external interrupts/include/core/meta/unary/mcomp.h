/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief [meta.unary.comp]
 *
 */

#ifndef MCOMP_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define MCOMP_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <mprim.h>
#include <mprop.h>
#include <mrel.h>
#include <mtrans.h>


#if defined(_MSC_VER)
#include <cstdint>
#elif defined(__GNUC__) || defined(__clang__)
#include <stdint.h>
#endif


namespace core {

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T>
		struct is_arithmetic_integer : bool_constant<is_integral_v<T> &&
			!is_same_v<T, bool> && !is_same_v<T, char>> {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Содержит результат проверки, являются ли тип арифметическим
	 *        целым типом.
	 *
	 * Это может быть полезно для создания шаблонов, которые требуют проверки
	 * типов на этапе компиляции, например, для создания условных конструкций
	 * или для обеспечения безопасности типов в шаблонных функциях и классах.
	 *
	 * @tparam T тип, который нужно проверить на соответствие арифметическому
	 *        целому типу
	 */
	template<typename T>
	inline constexpr bool is_arithmetic_integer_v = helper::is_arithmetic_integer<T>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/**
		* @brief Проверяет допустимость индекса для заданного списка типов.
		* @tparam I индекс проверяемого элемента
		* @tparam Args типы элементов списка
		*
		* Проверка выполняется последовательно:
		* 1. Допустимость типа индекса.
		* 2. Отсутствие отрицательного значения.
		* 3. Принадлежность индекса диапазону списка.
		*
		* if constexpr исключает инстанцирование проверок,
		* которые неприменимы к текущему типу индекса.
		*/
		template<auto I, typename... Args>
		struct is_valid_index {
			using index_type = pure_type_t<decltype(I)>;

			static constexpr bool value = []() noexcept {
				if constexpr(!is_arithmetic_integer_v<index_type>) {
					return false;
				} else if constexpr(is_signed_v<index_type> && I < 0) {
					return false;
				} else {
					return static_cast<uintmax_t>(I) < static_cast<uintmax_t>(sizeof...(Args));
				}
			}();
		};
	} /// !namespace helper
	/// @endcond

	/**
	* @brief Проверяет допустимость индекса для заданного списка типов.
	* @tparam I индекс проверяемого элемента
	* @tparam Args типы элементов списка
	*/
	template<auto I, typename... Args>
	inline constexpr bool is_valid_index_v = helper::is_valid_index<I, Args...>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template <typename, typename F, typename... Args>
		struct invoke_result {};

		template <typename F, typename... Args>
		struct invoke_result<void_t<decltype(declval<F>()(declval<Args>()...))>, F, Args...> {
			using type = decltype(declval<F>()(declval<Args>()...));
		};
	} /// !namespace helper
	/// @endcond

	template <typename F, typename... Args>
	using invoke_result_t = typename helper::invoke_result<void, F, Args...>::type;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template <typename, typename F, typename... Args>
		struct is_invocable : false_type {};

		template <typename F, typename... Args>
		struct is_invocable<void_t<decltype(declval<F>()(declval<Args>()...))>, F, Args...>
			: true_type {};
	} /// !namespace helper
	/// @endcond

	template<typename F, typename... Args>
	inline constexpr bool is_invocable_v = helper::is_invocable<void, F, Args...>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template <typename, typename R, typename F, typename... Args>
		struct is_invocable_r : false_type {};

		template <typename R, typename F, typename... Args>
		struct is_invocable_r<void_t<decltype(declval<F>()(declval<Args>()...))>, R, F, Args...>
			: bool_constant<is_same_v<core::pure_type_t<invoke_result_t<F, Args...>>, R>> {};
	} /// !namespace helper
	/// @endcond

	template <typename R, typename F, typename... Args>
	inline constexpr bool is_invocable_r_v = helper::is_invocable_r<void, R, F, Args...>::value;


} /// !namespace core

#endif /// !defined(MCOMP_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

