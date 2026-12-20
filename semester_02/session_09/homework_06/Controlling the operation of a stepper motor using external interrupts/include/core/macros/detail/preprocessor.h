/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief 
 *
 */

#ifndef PREPROCESSOR_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define PREPROCESSOR_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#define EXPAND(x) x
#define ARG_16(A1, A2, A3, A4, A5, A6, A7, A8, A9, A10, A11, A12, A13, A14, A15, A16, N, ...) N
#define HAS_COMMA(...)                                                                             \
    EXPAND(ARG_16(__VA_ARGS__, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0))
#define TRIGGER_PARENTHESIS_(...) ,

#define CAT5_IMPL(a, b, c, d, e) a##b##c##d##e
#define CAT5(a, b, c, d, e)                                                                        \
    CAT5_IMPL(a, b, c, d, e)

#define IS_EMPTY_CASE_0001 ,

#define IS_EMPTY_IMPL(_0, _1, _2, _3)                                                              \
	HAS_COMMA(CAT5(IS_EMPTY_CASE_, _0, _1, _2, _3))

#define IS_EMPTY(...)                                                                              \
	IS_EMPTY_IMPL(                                                                                 \
		HAS_COMMA(__VA_ARGS__),                                                                    \
		HAS_COMMA(TRIGGER_PARENTHESIS_ __VA_ARGS__),                                               \
		HAS_COMMA(__VA_ARGS__ ()),                                                                 \
		HAS_COMMA(TRIGGER_PARENTHESIS_ __VA_ARGS__ ())                                             \
	)

#define ARG_COUNT(A1, A2, A3, A4, A5, A6, A7, A8, A9, A10, A11, A12, A13, A14, A15, A16, N, ...) N
#define COUNT_ARGS_NONEMPTY(...)                                                                   \
    EXPAND(ARG_COUNT(__VA_ARGS__, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0))

#define CAT2_IMPL(a, b) a##b
#define CAT2(a, b) CAT2_IMPL(a, b)

#define COUNT_ARGS_SELECT_1(...) 0
#define COUNT_ARGS_SELECT_0(...)                                                                   \
    COUNT_ARGS_NONEMPTY(__VA_ARGS__)

#define COUNT_ARGS_SELECT(empty, ...)                                                              \
    CAT2(COUNT_ARGS_SELECT_, empty)(__VA_ARGS__)

#define COUNT_ARGS(...)                                                                            \
    EXPAND(COUNT_ARGS_SELECT(IS_EMPTY(__VA_ARGS__), __VA_ARGS__))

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


#define DECLARE_ENUM_IMPL(space_name, enum_type, enum_name, ...)                                   \
    namespace space_name {                                                                         \
         enum class enum_name : enum_type {                                                        \
              __VA_ARGS__                                                                          \
         };                                                                                        \
    }                                                                                              \
    template<>                                                                                     \
    struct enumerator_count<space_name::enum_name> {                                               \
		enum{ value = (COUNT_ARGS(__VA_ARGS__))} ;                                                 \
    };                                                                                             \
    template<>                                                                                     \
    struct enumerator_type<space_name::enum_name> {                                                \
			using type = enum_type;                                                                \
	}


#endif /// !defined(PREPROCESSOR_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

