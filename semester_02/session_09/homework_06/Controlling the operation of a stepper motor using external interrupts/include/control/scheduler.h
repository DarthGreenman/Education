/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef SCHEDULER_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define SCHEDULER_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <array.h>
#include <common.h>
#include <has_control.h>
#include <mprim.h>
#include <mcomp.h>
#include <mselect.h>
#include <mtrans.h>
#include <timer.h>
#include <utility.h>
#include <mprop.h>


namespace control {
	/**
	 * @brief Класс для управления задачами.
	 *
	 * Этот класс предоставляет интерфейс для управления задачами на микроконтроллере.
	 * Он позволяет присоединять задачи, отсоединять их и выполнять их по условию.
	 *
	 * @tparam N Количество задач, которые могут быть зарегистрированы.
	 * @tparam U Тип таймера, используемого для управления задачами.
	 */
	template<auto N, typename U = timer,
		typename = core::enable_if_t<has_is_tick_v<U>&& has_now_v<U>>>
	class scheduler {
		static_assert(core::is_arithmetic_integer_v<core::pure_type_t<decltype(N)>>,
			"The index must be an arithmetic integer type.");
		static_assert((core::is_signed_v<core::pure_type_t<decltype(N)>>&& N >= 0) ||
			core::is_unsigned_v<core::pure_type_t<decltype(N)>>,
			"A negative value for the number of elements is unacceptable.");
		using clock = U;
	public:
		constexpr scheduler() = default;

		scheduler(const scheduler&) = delete;
		scheduler(scheduler&&) = delete;
		~scheduler() = default;

		scheduler& operator=(const scheduler&) = delete;
		scheduler& operator=(scheduler&&) = delete;

		/**
		 * @brief Присоединяет задачу к списку исполняемых.
		 *
		 * Семантика:
		 * 1. Если, среди зарегистрированных задач текущей задачи нет,
		 *    то ее параметры записываются в незанятый элемент списка.
		 * 2. Если задача уже присутсвует, или нет свободных элементов
		 *    для записи формируется сообщение дл логирования.
		 * @tparam T     тип задачи
		 * @param task   задача
		 * @param period интервал между запусками
		 */
		template<typename T, typename = core::enable_if_t<control::has_invoke_v<T>>>
		FORCEINLINE void attach(T& task, unsigned long period) noexcept {
			if(core::find_if(_tasksheet.begin(), _tasksheet.end(),
				[&task](typename decltype(_tasksheet)::iterator it) { return it->task == &task; }) != _tasksheet.end()) {
				/* Логирование */
				return;
			}

			if(const auto it = core::find_if(_tasksheet.begin(), _tasksheet.end(),
				[](typename decltype(_tasksheet)::iterator it) { return it->task == nullptr; }); it != _tasksheet.end()) {
				*it = task_entry{ &task, &scheduler::invoke_adapter<T>, period, clock::now() };
			} else {
				/* Логирование */
			}
		}

		/**
		 * @brief  Отсоединяет задачу от списка исполняемых.
		 * @tparam T   тип задачи
		 * @param task задача
		 */
		template<typename T, typename = core::enable_if_t<control::has_invoke_v<T>>>
		FORCEINLINE void detach(const T& task) noexcept {
			if(const auto it = core::find_if(_tasksheet.begin(), _tasksheet.end(),
				[&task](typename decltype(_tasksheet)::iterator it) { return it->task == &task; }); it != _tasksheet.end()) {
				*it = task_entry{ nullptr, nullptr, 0U, 0U };
			} else {
				/* Логирование */
			}
		}

		/** @brief Отсоединяет все задачи. */
		FORCEINLINE constexpr void detach() noexcept {
			for(auto first = _tasksheet.begin(); first != _tasksheet.end(); ++first) {
				*first = task_entry{ nullptr, nullptr, 0U, 0U };
			}
		}

		/** @brief Выполняет задачи по условию. */
		FORCEINLINE void update() {
			if(!clock::is_tick()) {
				/* Логирование */
				return;
			}

			for(auto first = _tasksheet.begin(); first != _tasksheet.end(); ++first) {
				auto& [task, invoke, period, uptime] = *first;
				if(const auto now = clock::now(); invoke && (now - uptime) >= period) {
					uptime = now;
					(*invoke)(task);
				}
			}
		}

	private:
		/**
		 * @brief Перенаправляет внутренний вызов на вызов метода invoke
		 *        экземпляра класса типа T.
		 *
		 * @tparam T   тип задачи
		 * @param task задача
		 */
		template<typename T>
		static void invoke_adapter(void* task) { static_cast<T*>(task)->invoke(); }

		struct task_entry {
			void* task{};            /**< Указатель на задачу. */
			void(*invoke)(void*) {}; /**< Указатель на функцию адаптер. */
			unsigned long period{};  /**< Интервал между запусками. */
			unsigned long uptime{};  /**< Время последнего запуска. */
		};

		core::array<task_entry, N> _tasksheet{}; /**< Список зарегистрированных задач. */
	};

} /// !namespace control

#endif /// !defined(SCHEDULER_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

