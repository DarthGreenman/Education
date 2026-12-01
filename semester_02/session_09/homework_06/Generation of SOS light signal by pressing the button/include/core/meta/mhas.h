/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef MHAS_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define MHAS_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <mtrans.h>


/**
* @brief Генерирует реализацию метафункций, которые используются для
*        проверки свойств.
*
* @param trait    Имя формируемого признака (генерирует has_<trait>_v)
* @param return_t Ожидаемый тип возвращаемого значения
* @param expr     Выражение определенного синтаксиса содержащее имя
*                 проверяемого метода:
*                 core::declval<T>().method(__VA_ARGS__)
*                 core::declval<const T>().method(__VA_ARGS__)
*                 T::method(__VA_ARGS__)
*/
#define HAS_METHOD_IMPL(trait, return_t, expr)                                                     \
	namespace helper {                                                                             \
		 template<typename T, typename = void>                                                     \
			  struct has_##trait : core::false_type{};                                             \
                                                                                                   \
		 template<typename T>                                                                      \
		 	  struct has_##trait<T, core::enable_if_t<core::is_same_v<decltype(expr), return_t>>>  \
	               : core::true_type {};                                                           \
	     }                                                                                         \
                                                                                                   \
	template<typename T>                                                                           \
	inline constexpr bool has_##trait##_v = helper::has_##trait<T>::value

/**
* @brief Генерирует метафункцию для проверки наличия нестатического метода.
* @param trait    Имя формируемого признака (генерирует has_<trait>_v)
* @param return_t Ожидаемый тип возвращаемого значения
* @param method   Имя проверяемого метода
* @param ...      Список аргументов метода (опционально)
*/
#define HAS_METHOD(trait, return_t, method, ...) \
	HAS_METHOD_IMPL(trait, return_t, core::declval<T>().method(__VA_ARGS__))

/**
* @brief Генерирует метафункцию для проверки наличия нестатического
*        константного метода.
* @param trait    Имя формируемого признака (генерирует has_<trait>_v)
* @param return_t Ожидаемый тип возвращаемого значения
* @param method   Имя проверяемого метода
* @param ...      Список аргументов метода (опционально)
*/
#define HAS_CONST_METHOD(trait, return_t, method, ...) \
	HAS_METHOD_IMPL(trait, return_t, core::declval<const T>().method(__VA_ARGS__))

/**
* @brief Генерирует метафункцию для проверки наличия статического метода.
* @param trait    Имя формируемого признака (генерирует has_<trait>_v)
* @param return_t Ожидаемый тип возвращаемого значения
* @param method   Имя проверяемого метода
* @param ...      Список аргументов метода (опционально)
*/
#define HAS_STATIC_METHOD(trait, return_t, method, ...) \
	HAS_METHOD_IMPL(trait, return_t, T::method(__VA_ARGS__))


/**
* @brief Генерирует реализацию метафункций, которые используются для
*        проверки свойств.
*
* @param trait    Имя формируемого признака (генерирует has_<trait>_v)
* @param expr     Выражение определенного синтаксиса содержащее имя
*                 проверяемого метода:
*                 core::declval<T>().member
*                 T::member
*/
#define HAS_MEMBER_IMPL(trait, expr)                                                               \
    namespace helper {                                                                             \
         template<typename T, typename = void>                                                     \
         struct has_##trait : core::false_type {};                                                 \
                                                                                                   \
         template<typename T>                                                                      \
         struct has_##trait<T, core::void_t<decltype(expr)>>                                       \
              : core::true_type {};                                                                \
    }                                                                                              \
                                                                                                   \
template<typename T>                                                                               \
	inline constexpr bool has_##trait##_v = helper::has_##trait<T>::value

/**
* @brief Генерирует метафункцию для проверки наличия публичного поля.
* @param trait    Имя формируемого признака (генерирует has_<trait>_v)
* @param member   Имя проверяемого поля
*/
#define HAS_MEMBER(trait, member) \
    HAS_MEMBER_IMPL(trait, core::declval<T>().member)

/**
* @brief Генерирует метафункцию для проверки наличия публичного статического поля.
* @param trait    Имя формируемого признака (генерирует has_<trait>_v)
* @param member   Имя проверяемого поля
*/
#define HAS_MEMBER_STATIC(trait, member) \
     HAS_MEMBER_IMPL(trait, T::member)


#endif /// !defined(MHAS_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)