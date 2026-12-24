/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief [meta.pack]
 *
 */

#ifndef META_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define META_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <mprim.h>
#include <mprop.h>
#include <mrel.h>
#include <mtrans.h>
#include <mcomp.h>


namespace core {

	/**
	 * @brief Структура для представления последовательности целых,
	 *        положительных чисел.
	 *
	 * Структура может быть полезна для создания шаблонов, которые требуют
	 * генерации последовательности индексов на этапе компиляции. Например,
	 * для создания шаблонов классов и функций, которые должны работать с
	 * массивами или другими структурами данных, требующими доступа по индексам.
	 *
	 * @tparam Is пакет индексов, который представляет собой последовательность
	 *            целых, положительных чисел от 0 до N-1, где N - это количество
	 *            элементов в структуре данных, с которой работает шаблон.
	 */
	template <auto... Is>
	struct index_sequence {
		static_assert((... && is_arithmetic_integer_v<pure_type_t<decltype(Is)>>), "The index must be an arithmetic integer type.");
		static_assert((... && ((is_signed_v<pure_type_t<decltype(Is)>>&& Is >= 0) || is_unsigned_v<pure_type_t<decltype(Is)>>)), "A negative index is unacceptable.");
		using type = index_sequence;
	};

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/*
		 * Шаблон для генерации последовательности.
		 * Шаблон работает путем рекурсивного вызова самого себя, уменьшая
		 * значение N на каждом этапе и добавляя текущий индекс (N-1) к уже
		 * накопленным индексам (Is...). Когда N достигает 0, рекурсия
		 * останавливается. Результатом является тип index_sequence, содержащий
		 * последовательность целых, положительных чисел  от 0 до N-1.
		 *
		 * @tparam N  количество элементов, которые необходимо добавить
		 * @tparam Is уже имеющаяся последовательность
		 */
		template <auto N, auto... Is>
		struct make_index_sequence_impl : make_index_sequence_impl<N - 1, N - 1, Is...> {};

		/*
		 * Специализация шаблона для остановки рекурсии.
		 * Когда N достигает 0, тип index_sequence<Is...> будет использован
		 * как результат генерации последовательности целых, положительных
		 * чисел  от 0 до N-1.
		 *
		 * @tparam Is последовательности целых, положительных чисел от 0 до N-1,
		 *            которая была накоплена в процессе рекурсии.
		 */
		template <auto... Is>
		struct make_index_sequence_impl<0, Is...> : index_sequence<Is...> {};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Генератор последовательности целых, положительных чисел от 0 до N-1.
	 *
	 * Шаблон использует рекурсивную структуру make_index_sequence_impl для
	 * создания типа index_sequence, который содержит последовательность целых,
	 * положительных чисел от 0 до N-1. Это может быть полезно для создания
	 * шаблонов классов и функций, которые должны работать с массивами или
	 * другими структурами данных, требующими доступа по индексам.
	 *
	 * @tparam N количество элементов, которые нужно сгенерировать, обычно
	 *           соответствует количеству элементов в структуре данных, с
	 *           которой работает шаблон. Например, если N равно 5,то
	 *           результатом будет тип index_sequence<0, 1, 2, 3, 4>.
	 */
	template <auto N>
	using make_index_sequence = typename helper::make_index_sequence_impl<N>::type;


	/**
	 * @brief       Структура для представления пакета параметров.
	 * @tparam Args пакет параметров, который может содержать произвольное
	 *              количество типов
	 */
	template <typename... Args>
	struct package_of_types {};


	/**
	 * @brief     Структура для представления пакета значений (параметров
	 *            не типов).
	 * @tparam Is пакет параметров, который может содержать произвольное
	 *            количество значений.
	 */
	template <auto... Is>
	struct package_of_values {
		static_assert((... && is_arithmetic_integer_v<pure_type_t<decltype(Is)>>), "The index must be an arithmetic integer type.");
		static_assert((... && ((is_signed_v<pure_type_t<decltype(Is)>>&& Is >= 0) || is_unsigned_v<pure_type_t<decltype(Is)>>)), "A negative index is unacceptable.");
	};

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/*
		 * Структура для распаковки параметров.
		 * @tparam T пакет параметров
		 */
		struct expand_parameter_package {
			template <typename... T> constexpr expand_parameter_package(T...) {}
		};
	} // !namespace helper
	/// @endcond

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/*
		 * Проверяет уникальность типов в списке. Пустой список, или список из
		 * одного типа считаются уникальными.
		 */
		template<typename... Ts>
		struct is_unique_types : true_type {};

		/*
		 * Head сравнивается с каждым типом из Tail. После этого рекурсивно
		 * проверяется уникальность самого Tail. Список типов является уникальным
		 * только в том случае, если Head не встречается в Tail и все типы Tail
		 * уникальны.
		 *
		 *             is_unique_types<Head, Tail...>
		 *                        │
		 *                        ├── Head отсутствует в Tail...
		 *                        │
		 *                        └── is_unique_types<Tail...>
		 *                                     ↓
		 *                                    ...
		 *                                     ↓
		 *                             is_unique_types<>
		 *                                     ↓
		 *                                   true
		 */
		template<typename Head, typename... Tail>
		struct is_unique_types<Head, Tail...> {
			/*
			 * value истинно, если:
			 *   1. Head не встречается в Tail — !(is_same_v<Head, Tail> || ...)
			 *   2. Tail сам по себе уникален — is_unique_types<Tail...>::value
			 * Если Head найден в Tail — false (второе условие не вычисляется
			 * благодаря короткому замыканию &&).
			 */
			static constexpr bool value =
				!(is_same<Head, Tail>::value || ...) && is_unique_types<Tail...>::value;
		};

	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Возвращает значение проверки уникальности списка типов.
	 *
	 * Если каждый тип встречается в списке не более одного раза, возвращает true,
	 * иначе false.
	 */
	template<typename... Ts>
	inline constexpr bool is_unique_types_v = helper::is_unique_types<Ts...>::value;

} /// !namespace core

#endif /// !defined(META_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)
