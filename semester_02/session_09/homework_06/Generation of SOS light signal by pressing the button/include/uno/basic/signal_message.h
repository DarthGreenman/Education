
/**
 * @brief
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 */

#ifndef SIGNAL_MESSAGE_H_FOR_THE_ARDUINO_UNO_PROJECT
#define SIGNAL_MESSAGE_H_FOR_THE_ARDUINO_UNO_PROJECT

#include <array.h>
#include <common.h>
#include <has_devices.h>
#include <mcomp.h>
#include <mconstr.h>
#include <mrel.h>
#include <mselect.h>
#include <mtrans.h>
#include <saturation.h>
#include <timer.h>
#include <utility.h>


namespace uno {

	template <typename T, typename... Ts>
	class signal_message {
		static_assert((core::is_same_v<T, Ts> && ...), "All template parameters must be of the same type.");
		static_assert(core::is_arithmetic_integer_v<T>, "Only integer types are supported.");

	public:
		using time_type = core::pure_type_t<decltype(control::timer::now())>;
		constexpr signal_message() = default;

		/**
		 * @brief Инициализирует пакет параметров в последовательность
		 *        структур, которые определяют шифр сообщения.
		 *
		 * @param arg     экземпляр структуры шифра
		 * @param ...args пакет экземпляров структуры шифра
		 */
		template <typename U, typename... Us, core::enable_if_t<core::is_same_v<T, core::pure_type_t<U>> &&
			(core::is_same_v<Ts, core::pure_type_t<Us>> && ...), bool> = true>
		constexpr explicit signal_message(U&& arg, Us&&... args) noexcept : _codes{ core::forward<U>(arg), core::forward<Us>(args)... } {}

		signal_message(const signal_message&) = delete;
		signal_message(signal_message&&) = default;
		~signal_message() = default;

		signal_message& operator=(const signal_message&) = delete;
		signal_message& operator=(signal_message&&) = default;

		/**
		 * @brief Назначает устройство, которое будет посылать сообщение.
		 *
		 * Устройство должно предоставлять методы публичного интерфейса:
		 *      void on()  - включает лампу, гудок и т. п.
		 *      void off() - отключает
		 * @tparam U     тип устройства
		 * @param device экземпляр устройства
		 */
		template<typename U>
		FORCEINLINE void assign(U& device) noexcept {
			static_assert(has_on_v<U>, "The device must provide a method void on().");
			static_assert(has_off_v<U>, "The device must provide a method void off().");

			_device = &device;
			_on = &signal_message::on_adapter<U>;
			_off = &signal_message::off_adapter<U>;
		}

		/** @brief Запускает или перезапускает отправку. */
		FORCEINLINE void start() noexcept {
			_fsm = { 0U, 0U, false, true };
		}

		/** @brief Останавливает отправку. */
		FORCEINLINE void stop() noexcept {
			_fsm = { 0U, 0U, false, false };
			if(_device && _off)
				(*_off)(_device);
		}

		/** @brief Отправляет. */
		void send(/*time_type now*/) {
			const auto now = control::timer::now();
			if(!_fsm.active || !_device)
				return;

			if(_fsm.index_code >= _codes.size()) {
				_fsm.index_code = 0U;
				return;
			}

			auto code = [this]() noexcept {
				using W = core::make_wider_type_t<time_type>;
				const auto d = static_cast<W>((_codes[_fsm.index_code] >> 4) & 0b0000'1111) * 200U;
				const auto s = static_cast<bool>(_codes[_fsm.index_code] & 0b0000'1111);
				return core::pair<time_type, bool>{core::saturation_policy::template apply<time_type>(d), s};
			};
			auto [duration, signal] = code();

			/// Начало нового шага последовательности
			if(!_fsm.new_code) {
				_fsm.time_code = now;
				_fsm.new_code = true;
				
				signal ? (*_on)(_device) : (*_off)(_device);
				return;
			}

			/// Проверка истечения времени текущего шага
			if((now - _fsm.time_code) >= duration) {
				++_fsm.index_code;
				_fsm.new_code = false;
			}
		}

	private:
		/**
		 * @brief Перенаправляет внутренний вызов на вызов метода void on()
		 *        экземпляра класса типа U.
		 *
		 * @tparam U     тип устройства
		 * @param device экземпляр устройства
		 */
		template<typename U>
		static void on_adapter(void* device) { static_cast<U*>(device)->on(); }

		/**
		 * @brief Перенаправляет внутренний вызов на вызов метода void off()
		 *        экземпляра класса типа U.
		 *
		 * @tparam U     тип устройства
		 * @param device экземпляр устройства
		 */
		template<typename U>
		static void off_adapter(void* device) { static_cast<U*>(device)->off(); }

		const core::array<T, sizeof... (Ts) + 1U> _codes{};
		void* _device{};       /**< Указатель на устойство. */
		void(*_on)(void*) {};  /**< Указатель на функцию адаптер метода void on(). */
		void(*_off)(void*) {}; /**< Указатель на функцию адаптер метода void off(). */

		/// Состояние конечного автомата
		struct fsm {
			typename decltype(_codes)::size_type index_code{};
			time_type time_code{};
			bool new_code{};
			bool active{};
		};
		fsm _fsm{};
	};

	template <typename T, typename... Ts,
		core::enable_if_t<(core::is_same_v<core::pure_type_t<T>, core::pure_type_t<Ts>> && ...) &&
		core::is_arithmetic_integer_v<T>, bool> = true>
	signal_message(T&&, Ts&&...) -> signal_message<core::pure_type_t<T>, core::pure_type_t<Ts>...>;

}; /// !namespace uno

#endif /// !defined(SIGNAL_MESSAGE_H_FOR_THE_ARDUINO_UNO_PROJECT)
