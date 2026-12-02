/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 * 
 *  @brief Шаблон класса представляет набор разнородных значений
 *         фиксированного размера.
 */

#ifndef TUPLE_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define TUPLE_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <common.h>
#include <mcomp.h>
#include <mrel.h>
#include <mselect.h>
#include <mtrans.h>
#include <utility.h>


namespace core {
	/**
	* @brief Набор разнородных элементов фиксированного размера.
	* 
	* Каждый элемент набора имеет собственный тип и доступен
	* по индексу, заданному на этапе компиляции.
	*
	* Доступ к элементам осуществляется посредством get<I>().
	* Категория и cv-квалификаторы возвращаемой ссылки зависят
	* от категории и cv-квалификаторов объекта tuple.
	*
	* @note Пустой набор представлен специализацией tuple<>.
	* @tparam Args Типы элементов набора.
	*/
	template<typename... Args>
	struct tuple;
	/**
	* @brief Реализация набора, содержащего один или несколько элементов.
	* @tparam Head Тип первого элемента.
	* @tparam Tail Типы последующих элементов.
	*/
	template<typename Head, typename... Tail>
	struct tuple<Head, Tail...> : private tuple<Tail...> {
		/**
		* @brief Конструктор по умолчанию.
		*
		* Инициализирует все элементы набора значениями по умолчанию.
		* Доступность конструктора определяется возможностью
		* конструирования по умолчанию всех типов элементов.
		*/
		constexpr tuple() = default;

		/**
		 * @brief Конструктор с универсальной передачей аргументов.
		 * 
		 * Инициализирует элементы набора переданными аргументами,
		 * сохраняя их категории значений посредством forward().
		 *
		 * Количество аргументов должно соответствовать количеству
		 * элементов набора.
		 *
		 * Конструктор исключается из разрешения перегрузок при
		 * передаче единственного аргумента того же типа tuple,
		 * чтобы не перехватывать вызовы конструктора копирования.
		 *
		 * @tparam H Тип аргумента первого элемента.
		 * @tparam T Типы аргументов последующих элементов.
		 *
		 * @param head Аргумент для инициализации первого элемента.
		 * @param tail Аргументы для инициализации последующих элементов.
		 */
		template<typename H, typename... Ts, typename = enable_if_t<sizeof... (Tail) == sizeof... (Ts) &&
			!(sizeof...(Ts) == 0 && is_same_v<pure_type_t<H>, tuple>)>>
			constexpr tuple(H&& head, Ts&&... tail) : tuple<Tail...>(forward<Ts>(tail)...),
			_value{ forward<H>(head) } {}

		tuple(const tuple&) = default;
		tuple(tuple&&) = default;
		~tuple() = default;

		tuple& operator=(const tuple&) = default;
		tuple& operator=(tuple&&) = default;

		/**
		* @brief Получение элемента из константного lvalue-объекта.
		* @tparam I Индекс элемента.
		* @return Константная lvalue-ссылка на элемент.
		* 
		* @note Индекс проверяется на этапе компиляции.
		*/
		template<auto I, typename = enable_if_t<is_valid_index_v<I, Head, Tail...>>>
		[[nodiscard]] FORCEINLINE constexpr decltype(auto) get() const& noexcept {
			if constexpr(I == 0) {
				return (_value);
			} else {
				return static_cast<const tuple<Tail...>&>(*this).template get<I - 1>();
			}
		}

		/**
		* @brief Получение элемента из неконстантного lvalue-объекта.
		* @tparam I Индекс элемента.
		* @return Неконстантная lvalue-ссылка на элемент.
		*
		* @note Индекс проверяется на этапе компиляции.
		*/
		template<auto I, typename = enable_if_t<is_valid_index_v<I, Head, Tail...>>>
		[[nodiscard]] FORCEINLINE constexpr decltype(auto) get() & noexcept {
			if constexpr(I == 0) {
				return (_value);
			} else {
				return  static_cast<tuple<Tail...>&>(*this).template get<I - 1>();
			}
		}

		/**
		 * @brief Получение элемента из константного rvalue-объекта.
		 * @tparam I Индекс элемента.
		 * @return Константная rvalue-ссылка на элемент.
		 *
		 * @warning Возвращаемая ссылка не продлевает время жизни
		 *          объекта tuple. Использование ссылки после
		 *          уничтожения исходного объекта приводит
		 *          к неопределённому поведению.
		 *
		 * @note Индекс проверяется на этапе компиляции.
		 */
		template<auto I, typename = enable_if_t<is_valid_index_v<I, Head, Tail...>>>
		[[nodiscard]] FORCEINLINE constexpr decltype(auto) get() const&& noexcept {
			if constexpr(I == 0) {
				return static_cast<const Head&&>(_value);
			} else {
				return static_cast<const tuple<Tail...>&&>(*this).template get<I - 1>();
			}
		}

		/**
		* @brief Получение элемента из неконстантного rvalue-объекта.
		* @tparam I Индекс элемента.
		* @return Неконстантная rvalue-ссылка на элемент.
		*
		* @warning Возвращаемая ссылка не продлевает время жизни
		*          объекта tuple. Использование ссылки после
		*          уничтожения исходного объекта приводит
		*          к неопределённому поведению.
		*
		* @note Индекс проверяется на этапе компиляции.
		*/
		template<auto I, typename = enable_if_t<is_valid_index_v<I, Head, Tail...>>>
		[[nodiscard]] FORCEINLINE constexpr decltype(auto) get() && noexcept {
			if constexpr(I == 0) {
				return static_cast<Head&&>(_value);
			} else {
				return  static_cast<tuple<Tail...>&&>(*this).template get<I - 1>();
			}
		}

	private:
		Head _value;
	};
	/**
	* @brief Пустой набор элементов.
	*
	* Является терминальной специализацией рекурсивной реализации
	* tuple. Не содержит элементов и не предоставляет get().
	*/
	template<>
	struct tuple<> {};
}


#endif /// !defined(!TUPLE_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

