/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief [meta.select]
 *
 */

#ifndef MSELECT_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define MSELECT_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <mcat.h>
#include <mcomp.h>
#include <mtrans.h>


#if defined(_MSC_VER)
#include <cstdint>
#elif defined(__GNUC__) || defined(__clang__)
#include <stdint.h>
#endif


namespace core {

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template <bool B, typename T = void> struct enable_if {};
		template <typename T> struct enable_if<true, T> { using type = T; };
	} /// !namespace helper
	/// @endcond

	/**
	* @brief Выполняет условную компиляцию.
	*
	* Метафункция использует SFINAE, в частности для условного удаления
	* функций из набора кандидатов на основе признаков типов, что позволяет
	* создавать отдельные перегрузки функций или специализации на основе
	* различных признаков типов.
	*
	* @tparam B логическое значение, определяющее включать или исключать код
	* @tparam T тип, который будет использоваться, если B истинно
	*/
	template <bool B, typename T = void>
	using enable_if_t = typename helper::enable_if<B, T>::type;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<bool B, typename T, typename U> struct conditional { using type = T; };
		template<typename T, typename U> struct conditional<false, T, U> { using type = U; };
	} /// !namespace helper
	/// @endcond

	/**
	* @brief Предоставляет тип из двух типов.
	*
	* Метафункция определяет тип как T, если B истинно, в противном случае
	* как U.
	*
	* @tparam B логическое значение, определяющее тип
	* @tparam T тип, который будет использоваться, если B истинно
	* @tparam U тип, который будет использоваться, если B ложно
	*/
	template<bool B, typename T, typename U>
	using conditional_t = typename helper::conditional<B, T, U>::type;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/**
		 * @brief Формирует диагностическое сообщение при недопустимом индексе.
		 * @tparam I индекс, переданный в select_t
		 * @tparam N количество типов в исходном списке
		 * @tparam E параметр для выбора частичной специализации
		 *
		 * Каждая частичная специализация соответствует отдельной причине
		 * недопустимости индекса. Условия выбора специализаций взаимоисключающие.
		 */
		template<auto I, auto N, typename E = void>
		struct invalid_index;

		/**
		* @brief Индекс имеет недопустимый тип.
		*
		* Выбирается, если тип индекса не является допустимым целочисленным.
		*/
		template<auto I, auto N>
		struct invalid_index<I, N, enable_if_t<!is_arithmetic_integer_v<pure_type_t<decltype(I)>>>> {
			static_assert(is_arithmetic_integer_v<pure_type_t<decltype(I)>>, "The index must be an arithmetic integer type.");
			using type = void;
		};

		/**
		* @brief Индекс имеет отрицательное значение.
		*
		* Выбирается только для допустимого целочисленного типа,
		* если значение индекса отрицательное.
		*/
		template<auto I, auto N>
		struct invalid_index<I, N, enable_if_t<
			is_arithmetic_integer_v<pure_type_t<decltype(I)>> &&
			!((is_signed_v<pure_type_t<decltype(I)>>&& I >= 0) || is_unsigned_v<pure_type_t<decltype(I)>>)
		>
		> {
			static_assert((is_signed_v<pure_type_t<decltype(I)>>&& I >= 0) || is_unsigned_v<pure_type_t<decltype(I)>>, "A negative index is unacceptable.");
			using type = void;
		};

		/**
		 * @brief Индекс выходит за границы списка типов.
		 *
		 * Выбирается только для допустимого целочисленного типа
		 * с неотрицательным значением, если индекс не указывает
		 * на существующий элемент списка.
		 */
		template<auto I, auto N>
		struct invalid_index<I, N, enable_if_t<
			is_arithmetic_integer_v<pure_type_t<decltype(I)>> &&
			((is_signed_v<pure_type_t<decltype(I)>>&& I >= 0) || is_unsigned_v<pure_type_t<decltype(I)>>) &&
			!(static_cast<uintmax_t>(I) < static_cast<uintmax_t>(N))
			>
		> {
			static_assert(static_cast<uintmax_t>(I) < static_cast<uintmax_t>(N), "The index should point to an existing element.");
			using type = void;
		};


		/** @brief Выбирает тип по его индексу в списке типов. */
		template<auto I, typename... Args>
		struct select;

		/**
		 * @brief Выбирает алгоритм обработки индекса.
		 * @tparam B результат проверки допустимости индекса
		 * @tparam I проверяемый индекс
		 * @tparam Args типы элементов списка
		 *
		 * Специализации определяют дальнейшее действие:
		 * рекурсивный выбор, завершение рекурсии или диагностика ошибки.
		 */
		template<bool B, auto I, typename... Args>
		struct select_dispatch;

		/** @brief Проверяет индекс и передаёт управление диспетчеру. */
		template<auto I, typename Head, typename... Tail>
		struct select<I, Head, Tail...>
			: select_dispatch<
			is_valid_index_v<I, Head, Tail...>,
			I,
			Head,
			Tail...
			> {};

		/**
		 * @brief Допустимый ненулевой индекс.
		 *
		 * Выбирает следующий элемент списка, уменьшая индекс на единицу.
		 */
		template<auto I, typename Head, typename... Tail>
		struct select_dispatch<true, I, Head, Tail...> {
			using type = typename select<I - 1, Tail...>::type;
		};

		/**
		 * @brief Допустимый нулевой индекс.
		 *
		 * Завершает рекурсию и возвращает первый тип списка.
		 */
		template<typename Head, typename... Tail>
		struct select_dispatch<true, 0, Head, Tail...> {
			using type = Head;
		};

		/**
		 * @brief Недопустимый индекс.
		 *
		 * Передаёт управление диагностической структуре.
		 * Рекурсивный выбор типа в этой ветви не выполняется.
		 */
		template<auto I, typename Head, typename... Tail>
		struct select_dispatch<false, I, Head, Tail...> {
			using type = typename invalid_index<I, sizeof... (Tail) + 1>::type;
		};
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Предоставляет тип по его номеру в списке типов.
	 * @attention Следует учитывать, что тип void может быть корректным
	 *            результатом алгоритма выбора, если он присутствует в
	 *            исходном списке типов. При недопустимом индексе алгоритм
	 *            также завершает диспетчеризацию типом void, но сопровождает
	 *            это диагностическим сообщением.
	 *            Поэтому сам по себе возвращённый тип void не является
	 *            признаком ошибки. Гарантии алгоритма не распространяются
	 *            на код, который пытается использовать void для определения
	 *            корректности выбора.
	 *
	 * @tparam I       порядковый номер типа начиная с нуля
	 * @tparam ...Args список типов
	 */
	template<auto I, typename... Args>
	using select_t = typename helper::select<I, Args...>::type;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename...>
		struct nothing { using type = void; };
	} /// !namespace helper
	/// @endcond

	/**
	* @brief Шаблон для реализации аналога std::void_t в C++17.
	*
	* Независимо от списка переданных типов всегда определяет вложенный тип
	* type = void. Используется исключительно в SFINAE-проверках.
	* @tparam T список типов, для которых определяется void_t
	*/
	template<typename... T>
	using void_t = typename helper::nothing<T...>::type;

} /// !namespace core

#endif /// !defined(MSELECT_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

