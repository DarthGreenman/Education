/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef PAIR_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define PAIR_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <common.h>
#include <mcomp.h>
#include <mselect.h>
#include <utility.h>


namespace core_fox {

	/*
	 * 1. Хранит два элемента заданных типов.
	 * 2. Допускаются обычные объекты и ссылки, если реализация обеспечивает 
	 *    корректное хранение и конструирование.
	 * 3. pair не владеет объектами, на которые ссылаются его ссылочные элементы.
	 * 4. Изменение внешнего объекта через другой доступ не считается нарушением
	 *    контракта pair.
	 */

	template<typename T, typename U>
	struct pair {
		/*
		 * Выполняет инициализацию по умолчанию (value-initialization)
		 * обоих элементов пары — first и second.
		 * Конструктор участвует в разрешении перегрузки тогда и только тогда,
		 * когда оба выражения:
		 *    std::is_default_constructible_v<T>
		 *    std::is_default_constructible_v<U>
		 * истинны.
		 * Конструктор является явным (explicit) тогда и только тогда,
		 * когда хотя бы один из типов T или U не является неявно
		 * конструируемым по умолчанию.
		 */
		//constexpr pair() = default;
		 /*
		  * Инициализирует первый элемент значением std::forward<V>(x),
		  * второй — значением std::forward<W>(y).
		  * Конструктор участвует в разрешении перегрузки тогда и только тогда,
		  * когда оба выражения:
		  *    std::is_constructible_v<T, V>
		  *    std::is_constructible_v<U, W>
		  * истинны.
		  * Конструктор является явным (explicit) тогда и только тогда,
		  * когда хотя бы одно из выражений:
		  *    std::is_convertible_v<T, V>
		  *    std::is_convertible_v<U, W>
		  * ложно.
		  */
		//template<typename V, typename W>
		//constexpr pair(V&& x, W&& y) : first{ core::forward<V>(x) }, second{ core::forward<W>(y) } {}

		template<typename V, typename W, 
			typename = core::enable_if_t<core::is_constructible_v<T, V&&> && core::is_constructible_v<U, W&&>>>
		constexpr pair(V&& x, W&& y) : first{ core::forward<V>(x) }, second{ core::forward<W>(y) } {}

		//pair(const pair&) = default;

		/*
		 * Инициализирует первый элемент значением p.first, а второй — значением p.second.
		 * Конструктор участвует в разрешении перегрузки тогда и только тогда,
		 * когда оба выражения:
		 *    std::is_constructible_v<T, const V&>
		 *    std::is_constructible_v<U, const W&>
		 * истинны.
		 * Конструктор является явным (explicit) тогда и только тогда,
		 * когда хотя бы одно из выражений:
		 *    std::is_convertible_v<const V&, T>
		 *    std::is_convertible_v<const W&, U>
		 * ложно.
		 */
		//template<typename V, typename W>
		//pair(const pair<V, W>& p) : first{ p.first }, second{ p.second } {}

		//pair(pair&&) = default;

		/*
		 * Инициализирует первый элемент значением std::forward<V>(p.first),
		 * второй — значением std::forward<W>(p.second).
		 * Конструктор участвует в разрешении перегрузки тогда и только тогда,
		 * когда оба выражения:
		 *    std::is_constructible_v<T, V>
		 *    std::is_constructible_v<U, W>
		 * истинны.
		 * Конструктор является явным (explicit) тогда и только тогда,
		 * когда хотя бы одно из выражений:
		 *    std::is_convertible_v<V, T>
		 *    std::is_convertible_v<W, U>
		 * ложно.
		 */
		//template<typename V, typename W>
		//pair(pair<V, W>&& p) : first{ core::forward<V>(p.first) },
		//	second{ core::forward<W>(p.second) } {}

		//~pair() = default;

		pair& operator=(const pair&) = default;
		pair& operator=(pair&&) = default;


		template<auto N, core::enable_if_t<core::is_valid_index_v<N, T, U>&& N == 0, bool> = true>
		[[nodiscard]] FORCEINLINE constexpr decltype(auto) get() const noexcept { return (first); }

		template<auto N, core::enable_if_t<core::is_valid_index_v<N, T, U>&& N == 1, bool> = true>
		[[nodiscard]] FORCEINLINE constexpr decltype(auto) get() const noexcept { return (second); }

		T first;
		U second;
	};

	//template<typename T, typename U>
	//pair(T&&, U&&) -> pair<T, U>;

	//template<typename T, typename U>
	//pair(T&&, U&&) -> pair<core::pure_type_t<T>, core::pure_type_t<U>>;

	template<typename T, typename U>
	[[nodiscard]] constexpr pair<T, U> make_pair(T&& first, U&& second) noexcept {
		return pair<T, U>{ core::forward<T>(first), core::forward<U>(second) };
	}

	template<typename T, typename U>
	[[nodiscard]] constexpr bool operator==(const pair<T, U>& lhs, const pair<T, U>& rhs) noexcept {
		return lhs.first == rhs.first && lhs.second == rhs.second;
	}
	template<typename T, typename U>
	[[nodiscard]] constexpr bool operator!=(const pair<T, U>& lhs, const pair<T, U>& rhs) noexcept {
		return !(lhs == rhs);
	}
	template<typename T, typename U>
	[[nodiscard]] constexpr bool operator<(const pair<T, U>& lhs, const pair<T, U>& rhs) noexcept {
		return lhs.first < rhs.first || (!(rhs.first < lhs.first) && lhs.second < rhs.second);
	}

} /// !namespace core

#endif /// !defined(PAIR_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)