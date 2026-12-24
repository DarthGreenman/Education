/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief 
 *
 */

#ifndef DECLARE_ENUM_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define DECLARE_ENUM_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <preprocessor.h>


#if defined(_MSC_VER)
#include <cstdint>
#elif defined(__GNUC__) || defined(__clang__)
#include <stdint.h>
#endif


namespace core {
	/**
	 * @brief    Метафункция для получения количества элементов перечисления.
	 * @tparam T Тип перечисления.
	 */
	template<typename T>
	struct enumerator_count { enum { value = 0 }; };
	/**
	 * @brief    Метафункция для получения типа перечислителя.
	 * @tparam T Тип перечисления.
	 */
	template<typename T>
	struct enumerator_type { using type = void; };
	
	template<typename T>
	inline constexpr unsigned enumerator_count_v = enumerator_count<T>::value;

	template<typename T>
	using enumerator_type_t = typename enumerator_type<T>::type;
}

/**
 * @brief Макрос для объявления перечисления и его свойств.
 *
 * Этот макрос позволяет объявить перечисление с заданным пространством имен,
 * типом и именем, а также определить количество элементов и тип перечислителя.
 *
 * @param space_name Имя пространства имен для перечисления.
 * @param enum_type  Тип перечисления (например, uint8_t).
 * @param enum_name  Имя перечисления.
 * @param ...        Список элементов перечисления.
 */
#define DECLARE_EVENT(enum_name, ...) \
    DECLARE_ENUM_IMPL(event, uint8_t, enum_name, __VA_ARGS__);


#endif /// !defined(DECLARE_ENUM_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

