/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief [meta.unary.prop]
 * Стандарт определяет complete type через противоположное понятие
 * — incomplete type.
 * Оригинальная формулировка: A class that has been declared but not
 * defined, an enumeration type in certain contexts ([dcl.enum]),
 * or an array of unknown bound or of incomplete element type, is
 * an incompletely-defined object type. Incompletely-defined object
 * types and cv void are incomplete types ([basic.fundamental]).
 * Objects shall not be defined to have an incomplete type.
 *
 * Перевод: Класс, который был объявлен, но не определён, перечислимый
 * тип в определённых контекстах, либо массив неизвестной границы
 * или массив с неполным типом элемента, является неполностью определённым
 * объектным типом. Неполностью определённые объектные типы и cv void
 * являются неполными типами.
 *
 * Объекты не должны определяться с неполным типом.
 * Стандарт относит к неполным типам:
 *  - void, const void, volatile void, const volatile void;
 *  - объявленный, но ещё не определённый класс;
 *  - массив неизвестной границы (int[]);
 *  - массив с неполным типом элемента.
 *
 * Соответственно, полный тип (complete type) — это тип, который
 * не является неполным (incomplete type).
 */

#ifndef MPROP_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define MPROP_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <mprim.h>
#include <mtrans.h>

namespace core {

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T>
		struct is_signed : false_type {};

		template<> struct is_signed<signed char> : true_type {};
		template<> struct is_signed<short int> : true_type {};
		template<> struct is_signed<int> : true_type {};
		template<> struct is_signed<long int> : true_type {};
		template<> struct is_signed<long long int> : true_type {};
		template<> struct is_signed<float> : true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Содержит результат проверки, является ли тип T знаковым целым числом.
	 *
	 * Это может быть полезно для создания шаблонов классов и функций, которые
	 * должны работать только с знаковыми целыми числами, обеспечивая тем самым
	 * более гибкую и оптимизированную реализацию.
	 * Например, если T является int, то is_signed_v будет истинным, а если T
	 * является unsigned int, то is_signed_v будет ложным.
	 *
	 * @tparam T тип, который нужно проверить на соответствие знаковому
	 *           целому числу
	 */
	template<typename T>
	inline constexpr bool is_signed_v = helper::is_signed<T>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T>
		struct is_unsigned : false_type {}; /// ДОБАВИТЬ НОВЫЕ БЕЗЗНАКОВЫЕ

		template<> struct is_unsigned<unsigned char> : true_type {};
		template<> struct is_unsigned<unsigned short int> : true_type {};
		template<> struct is_unsigned<unsigned int> : true_type {};
		template<> struct is_unsigned<unsigned long int> : true_type {};
		template<> struct is_unsigned<unsigned long long int> : true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Содержит результат проверки, является ли тип T беззнаковым
	 *        целым числом.
	 *
	 * Это может быть полезно для создания шаблонов классов и функций, которые
	 * должны работать только с беззнаковыми целыми числами, обеспечивая тем
	 * самым более гибкую и оптимизированную реализацию.
	 * Например, если T является unsigned int, то is_unsigned_v будет истинным,
	 * а если T является int, то is_unsigned_v будет ложным.
	 *
	 * @tparam T тип, который нужно проверить на соответствие беззнаковому
	 *           целому числу
	 */
	template<typename T>
	inline constexpr bool is_unsigned_v = helper::is_unsigned<T>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {

		template <typename T, typename = void>
		struct is_complete : core::false_type {};

		template <typename T>
		struct is_complete<
			T, core::enable_if_t<core::is_lvalue_reference_v<T> || core::is_rvalue_reference_v<T>>
		> : core::true_type {};

		template <typename T>
		struct is_complete<
			T, core::enable_if_t<!(core::is_lvalue_reference_v<T> || core::is_rvalue_reference_v<T>)
			&& sizeof(T)>
		> : core::true_type {};

	} /// !namespace helper
	/// @endcond

	template <typename T>
	inline constexpr bool is_complete_v = helper::is_complete<T>::value;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template <typename, typename T, typename... Args>
		struct is_constructible : false_type {};

		template <typename T, typename... Args>
		struct is_constructible<void_t<decltype(T(declval<Args>()...))>, T, Args...>
			: true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Содержит результат проверки, можно ли создать объект типа T с
	 *        использованием аргументов типов Args.
	 *
	 * Это может быть полезно для создания шаблонов классов и функций, которые
	 * должны работать только с типами, которые могут быть сконструированы с
	 * определенными аргументами, обеспечивая тем самым более гибкую и
	 * оптимизированную реализацию.
	 * Например, если T является std::string и Args содержит const char*, то
	 * is_constructible_v будет истинным, так как std::string может быть
	 * сконструирован из const char*.
	 *
	 * @tparam T тип, который нужно проверить на возможность создания
	 * @tparam Args типы аргументов, которые будут использоваться для создания
	 */
	template <typename T, typename... Args>
	inline constexpr bool is_constructible_v = helper::is_constructible<void, T, Args...>::value;

} ///! namespace core

#endif /// !defined(MPROP_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)	

