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
		task(M&& method, T&& object, Args&&... args) : _method{ core::forward<M>(method) },
			_object{ core::forward<T>(object) }, _args{ core::forward<Args>(args)... } {}

		task(const task&) = delete;
		task(task&&) = delete;
		~task() = default;

		task& operator=(const task&) = delete;
		task& operator=(task&&) = delete;

		FORCEINLINE void invoke() { invoke_impl(core::make_index_sequence<sizeof...(Args)>{}); }

	private:
		template<typename U = T, auto... Is>
		FORCEINLINE core::enable_if_t<core::is_pointer_v<core::pure_type_t<U>>, void>
			invoke_impl(core::index_sequence<Is...>) {
			(_object->*_method)(_args.template get<Is>()...);
		}

		template<typename U = T, auto... Is>
		FORCEINLINE core::enable_if_t<!core::is_pointer_v<core::pure_type_t<U>>, void>
			invoke_impl(core::index_sequence<Is...>) {
			(_object.*_method)(_args.template get<Is>()...);
		}

	private:
		M _method;                                     /**< Хранение типа M. */
		T _object;                                     /**< Хранение типа T. */
		core::tuple<core::pure_type_t<Args>...> _args; /**< Собственное хранение аргументов без ссылочности. */
	};

	template<typename M, typename T, typename... Args>
	task(M&&, T&&, Args&&...) -> task<core::pure_type_t<M>, core::pure_type_t<T>,
		core::pure_type_t<Args>...>;

} /// !namespace control

#endif /// !defined(TASK_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

