/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief [meta.unary.cat]
 * 
 */

#ifndef MCAT_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define MCAT_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

namespace core {

	template<bool B>
	struct bool_constant { static constexpr bool value = B;	};

	using true_type = bool_constant<true>;
	using false_type = bool_constant<false>;

	template<bool B>
	inline constexpr bool bool_constant_v = bool_constant<B>::value;

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T> 
		struct is_void : false_type {};
		
		template<> struct is_void<void> : true_type {};
		template<> struct is_void<const void> : true_type {};
		template<> struct is_void<volatile void> : true_type {};
		template<> struct is_void<const volatile void> : true_type {};
	} /// !namespace helper
	/// @endcond

	template<typename T>
	constexpr bool is_void_v = helper::is_void<T>::value;

	
	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T>
		struct is_pointer : false_type {};

		template<typename T> struct is_pointer<T*> : true_type {};
		template<typename T> struct is_pointer<T* const> : true_type {};
		template<typename T> struct is_pointer<T* volatile> : true_type {};
		template<typename T> struct is_pointer<T* const volatile> : true_type {};
	} /// !namespace helper
	/// @endcond

	template<typename T>
	constexpr bool is_pointer_v = helper::is_pointer<T>::value;
	
	
	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T> 
		struct is_integral : false_type {};

		template<> struct is_integral<bool> : true_type {};
		template<> struct is_integral<char> : true_type {};

		template<> struct is_integral<wchar_t> : true_type {};
		template<> struct is_integral<char16_t> : true_type {};
		template<> struct is_integral<char32_t> : true_type {};

		template<> struct is_integral<signed char> : true_type {};
		template<> struct is_integral<short int> : true_type {};
		template<> struct is_integral<int> : true_type {};
		template<> struct is_integral<long int> : true_type {};
		template<> struct is_integral<long long int> : true_type {};

		template<> struct is_integral<unsigned char> : true_type {};
		template<> struct is_integral<unsigned short int> : true_type {};
		template<> struct is_integral<unsigned int> : true_type {};
		template<> struct is_integral<unsigned long int> : true_type {};
		template<> struct is_integral<unsigned long long int> : true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Содержит результат проверки, является ли тип T целым числом.
	 *
	 * Это может быть полезно для создания шаблонов классов и функций, которые 
	 * должны работать только с целыми числами, обеспечивая тем самым более 
	 * гибкую и оптимизированную реализацию. 
	 * Например, если T является int, то is_integral_v будет истинным, а если T 
	 * является float, то is_integral_v будет ложным.
	 *
	 * @tparam T тип, который нужно проверить на соответствие целому числу
	 */
	template<typename T>
	inline constexpr bool is_integral_v = helper::is_integral<T>::value;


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
		template<typename T> 
		struct is_floating_point : false_type {};

		template<> struct is_floating_point<float> : true_type {};
		template<> struct is_floating_point<double> : true_type {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief 
	 * @tparam T 
	 */
	template<typename T>
	inline constexpr bool is_floating_point_v = helper::is_floating_point<T>::value;

} ///! namespace core

#endif /// !defined(MCAT_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)	

