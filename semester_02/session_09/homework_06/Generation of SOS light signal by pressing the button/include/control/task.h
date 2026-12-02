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
#include <mcat.h>
#include <mpack.h>
#include <mselect.h>
#include <mtrans.h>
#include <tuple.h>
#include <utility.h>


namespace control {

	template <typename M, typename T, typename... Args>
	class task {
	public:
		constexpr task() = delete;

		template<typename F, typename U, typename... Ps, core::enable_if_t<sizeof...(Args) == sizeof...(Ps) &&
			!(sizeof...(Ps) == 0 && core::is_same_v<core::pure_type_t<F>, task>) && 
			core::is_same_v<core::pure_type_t<F>, M> && 
			core::is_same_v<core::pure_type_t<T>, U>, 
			bool> = true>
		task(F&& method, U&& object, Ps&&... args) : _method{ core::forward<F>(method) },
			_object{ core::forward<U>(object) }, _args{ core::forward<Ps>(args)... } {}

		task(const task&) = delete;
		task(task&&) = delete;
		~task() = default;

		task& operator=(const task&) = delete;
		task& operator=(task&&) = delete;

		FORCEINLINE void invoke() {	
			invoke_impl(core::bool_constant<core::is_pointer_v<core::pure_type_t<T>>>{},
				core::make_index_sequence<sizeof...(Args)>{}
			);
		}

	private:
		template<size_t... Is>		
		FORCEINLINE void invoke_impl(core::true_type, core::index_sequence<Is...>) {
			(_object->*_method)(_args.template get<Is>()...);
		}

		template<size_t... Is>		
		FORCEINLINE void invoke_impl(core::false_type, core::index_sequence<Is...>) {
			(_object.*_method)(_args.template get<Is>()...);
		}

	private:
		M _method;                                     /**< Хранение типа M. */
		T _object;                                     /**< Хранение типа T. */
		core::tuple<core::pure_type_t<Args>...> _args; /**< Собственное хранение аргументов без ссылочности. */
	};

	template<typename F, typename U, typename... Ps>
	task(F&&, U&&, Ps&&...) -> task<core::pure_type_t<F>, core::pure_type_t<U>,
		core::pure_type_t<Ps>...>;

} /// !namespace control

#endif /// !defined(TASK_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

