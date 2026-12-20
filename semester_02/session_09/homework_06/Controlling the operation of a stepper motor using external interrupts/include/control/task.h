/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef TASK_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define TASK_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <common.h>
#include <mprim.h>
#include <mcomp.h>
#include <mpack.h>
#include <mrel.h>
#include <mselect.h>
#include <mtrans.h>
#include <tuple.h>
#include <utility.h>


namespace control {
	/**
	 * @brief Класс для создания задач.
	 *
	 * @tparam M Тип функции-члена.
	 * @tparam T Тип объекта.
	 * @tparam Args Пакет типов аргументов.
	 */
	template <typename M, typename T, typename... Args>
	class task {
	public:
		constexpr task() = delete;
		/**
		 * @brief Конструктор для создания задачи.
		 *
		 * @param method Функция-член, которую нужно вызвать.
		 * @param object Объект, на котором будет вызвана функция-член.
		 * @param args Аргументы, которые будут переданы функции-член.
		 */
		template<typename F, typename U, typename... Ps, core::enable_if_t<sizeof...(Args) == sizeof...(Ps) &&
			!(sizeof...(Ps) == 0 && core::is_same_v<core::pure_type_t<F>, task>) &&
			core::is_same_v<core::pure_type_t<F>, M>&&
			core::is_same_v<core::pure_type_t<T>, U>,
			bool> = true>
		task(F && method, U && object, Ps&&... args) : _method{ core::forward<F>(method) },
			_object{ core::forward<U>(object) }, _args{ core::forward<Ps>(args)... } {}

		task(const task&) = delete;
		task(task&&) = delete;
		~task() = default;

		task& operator=(const task&) = delete;
		task& operator=(task&&) = delete;

		/** @brief Метод для вызова функции-члена с аргументами. */
		FORCEINLINE void invoke() {
			invoke_impl(core::bool_constant<core::is_pointer_v<core::pure_type_t<T>>>{},
				core::make_index_sequence<sizeof...(Args)>{}
			);
		}

	private:
		/**
		 * @brief Метод для вызова функции-члена с аргументами.
		 * 
		 * @tparam Is Индексы аргументов.
		 * @param core::true_type Указывает, что объект является указателем.
		 * @param core::index_sequence<Is...> Последовательность индексов аргументов.
		 */
		template<size_t... Is>
		FORCEINLINE void invoke_impl(core::true_type, core::index_sequence<Is...>) {
			(_object->*_method)(eval_arg(core::bool_constant<core::is_invocable_v<decltype(_args.template get<Is>())>>{},
				_args.template get<Is>())...);
		}
		/**
		 * @brief Метод для вызова функции-члена с аргументами.
		 *
		 * @tparam Is Индексы аргументов.
		 * @param core::false_type Указывает, что объект не является указателем.
		 * @param core::index_sequence<Is...> Последовательность индексов аргументов.
		 */
		template<size_t... Is>
		FORCEINLINE void invoke_impl(core::false_type, core::index_sequence<Is...>) {
			(_object.*_method)(eval_arg(core::bool_constant<core::is_invocable_v<decltype(_args.template get<Is>())>>{},
				_args.template get<Is>())...);
		}
		/**
		 * @brief Метод для оценки аргумента.
		 *
		 * @tparam Arg Тип аргумента.
		 * @param core::false_type Указывает, что аргумент не является вызываемым.
		 * @param arg Аргумент для оценки.
		 * @return Результат оценки аргумента.
		 */
		template <typename Arg>
		FORCEINLINE static decltype(auto) eval_arg(core::false_type, Arg& arg)
			noexcept { return (arg); }
		/**
		 * @brief Метод для оценки аргумента.
		 *
		 * @tparam Arg Тип аргумента.
		 * @param core::true_type Указывает, что аргумент является вызываемым.
		 * @param arg Аргумент для оценки.
		 * @return Результат оценки аргумента.
		 */
		template <typename Arg>
		FORCEINLINE static decltype(auto) eval_arg(core::true_type, Arg& arg) noexcept {
			return eval_invocable(core::bool_constant<core::is_void_v<core::invoke_result_t<Arg&>>>{}, arg);
		}
		/**
		 * @brief Метод для оценки вызываемого аргумента.
		 *
		 * @tparam Arg Тип аргумента.
		 * @param core::false_type Указывает, что вызываемый аргумент не возвращает void.
		 * @param arg Аргумент для оценки.
		 * @return Результат вызова аргумента.
		 */
		template <typename Arg>
		FORCEINLINE static decltype(auto) eval_invocable(core::false_type, Arg& arg)
			noexcept(noexcept(arg())) { return arg(); }
		/**
		 * @brief Метод для оценки вызываемого аргумента.
		 *
		 * @tparam Arg Тип аргумента.
		 * @param core::true_type Указывает, что вызываемый аргумент возвращает void.
		 * @param arg Аргумент для оценки.
		 */
		template <typename Arg>
		FORCEINLINE static decltype(auto) eval_invocable(core::true_type, Arg& arg)
			noexcept { return (arg); }

	private:
		M _method;                                     /**< Хранение типа M. */
		T _object;                                     /**< Хранение типа T. */
		core::tuple<core::pure_type_t<Args>...> _args; /**< Собственное хранение аргументов без ссылочности. */
	};
	/**
	 * @brief Шаблон для вывода типа task.
	 *
	 * @tparam F Тип функции-члена.
	 * @tparam U Тип объекта.
	 * @tparam Ps Пакет типов аргументов.
	 */
	template<typename F, typename U, typename... Ps>
	task(F&&, U&&, Ps&&...) -> task<core::pure_type_t<F>, core::pure_type_t<U>,
		core::pure_type_t<Ps>...>;

} /// !namespace control

#endif /// !defined(TASK_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

