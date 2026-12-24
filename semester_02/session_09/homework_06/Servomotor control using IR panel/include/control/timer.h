/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef TIMER_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define TIMER_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <common.h>


#ifdef HAL
#include <avr_def.h>
#include <avr_interrupt.h>
#include <avr_io.h>
#else
#include <Arduino.h>
#endif


#if defined(_MSC_VER)
#include <cstdint>
#elif defined(__GNUC__) || defined(__clang__)
#include <stdint.h>
#endif

#if defined(__AVR__)
extern "C" void TIMER1_COMPA_vect(void) __attribute__((signal));
#else
extern "C" void TIMER1_COMPA_vect(void);
#endif

namespace control {
	/**
	 * @brief Класс для управления таймером.
	 *
	 * Этот класс предоставляет интерфейс для управления таймером на микроконтроллере.
	 * Он позволяет запускать таймер, проверять его состояние и получать текущее время с момента старта.
	 */
	class timer {
	public:
		friend void ::TIMER1_COMPA_vect();

		constexpr timer() = delete;
		timer(const timer&) = delete;
		timer(timer&&) = delete;

		timer& operator=(const timer&) = delete;
		timer& operator=(timer&&) = delete;

		~timer() = delete;

		/** @brief Запускает. */
		static void start() noexcept;
		/**
		 * @brief Предоставляет статус состояния.
		 *
		 * Проверяет установленный бит в регистре TCCR1B, тактового источника
		 * (CS1x). Если все биты CS12/CS11/CS10 равны 0 — таймер остановлен.
		 *
		 * @return true, если работает, иначе false
		 */
		[[nodiscard]] static FORCEINLINE auto is_tick() noexcept {
			return  (TCCR1B & (_BV(CS10) | _BV(CS11) | _BV(CS12))) != 0;
		}
		/**
		 * @brief Предоставляет время с момента старта.
		 * @return значение промежутка времени от момента старта до
		 *         момента запроса
		 */
		[[nodiscard]] static FORCEINLINE auto now() noexcept {
			const auto s = SREG; /**< Запоминает текущее состояние флага. */
			cli();
			const auto n = _uptime;
			SREG = s; /**< Восстанавливает состояние флага.*/
			return n;
		}

	private:
		static volatile uint32_t _uptime;
	};

} /// !namespace control

#endif /// !defined(TIMER_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

