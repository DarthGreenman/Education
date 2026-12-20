/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * brief Природа и режимы работы сигналов.
 *
 */

#ifndef BASIC_TYPES_H_FOR_THE_ARDUINO_UNO_PROJECT
#define BASIC_TYPES_H_FOR_THE_ARDUINO_UNO_PROJECT

#include <mprim.h>
#include <mrel.h>
#include <mselect.h>


#ifdef HAL
#include <arduino_def.h>
#else
#include <Arduino.h>
#endif


#if defined(_MSC_VER)
#include <cstdint>
#elif defined(__GNUC__) || defined(__clang__)
#include <stdint.h>
#endif


namespace uno {
	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/*
		 * Сигнал может быть аналоговым или цифровым, и его значения определяется
		 * параметрами Low и High.
		 * Тип сигнала определяется типом данных Low и High, которые должны быть
		 * целыми и беззнаковыми.
		 * @tparam Low  сингал отсутствует: 0 для аналового и цифрового
		 * @tparam High максимальное значение для: аналового - 1023; цифрового - 1
		 */
		template<auto Low, auto High, typename = core::enable_if_t<core::is_unsigned_v<decltype(Low)>&&
			core::is_unsigned_v<decltype(High)>&& core::is_same_v<decltype(Low), decltype(High)> && (Low <= High)>
		>
		struct signal {
			using value_type = decltype(Low);
			static constexpr auto low = Low;
			static constexpr auto high = High;
		};
	} /// !namespace helper
	/// @endcond

	/// Предопределённые типы сигналов
	using analog_signal = helper::signal<static_cast<uint16_t>(0), static_cast<uint16_t>(1023)>;
	using digital_signal = helper::signal<static_cast<uint8_t>(0), static_cast<uint8_t>(1)>;

	/// Константы для удобства использования
	template <typename T> inline constexpr auto is_analog_signal_v = core::is_same_v<T, analog_signal>;
	template <typename T> inline constexpr auto is_digital_signal_v = core::is_same_v<T, digital_signal>;
	template <typename T> inline constexpr auto is_correct_signal_v = is_analog_signal_v<T> || is_digital_signal_v<T>;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		/*
		 * Режимы работы канала.
		 * @tparam Mode константы из Arduino.h или arduino_def.h:
		 *              INPUT,
		 *              INPUT_PULLUP,
		 *              OUTPUT
		 */
		template<uint8_t Mode, core::enable_if_t<Mode == INPUT || Mode == INPUT_PULLUP || Mode == OUTPUT, bool> = true>
		struct direct_pin_mode {
			static constexpr auto value = Mode;
		};
	} /// !namespace helper
	/// @endcond

	/// Предопределённые типы режимов работы канала
	using input_mode = helper::direct_pin_mode<INPUT>;
	using input_pullup_mode = helper::direct_pin_mode<INPUT_PULLUP>;
	using output_mode = helper::direct_pin_mode<OUTPUT>;

	/// Константы для удобства использования
	template <typename T> inline constexpr auto is_input_mode_v = core::is_same_v<T, input_mode>;
	template <typename T> inline constexpr auto is_input_pullup_mode_v = core::is_same_v<T, input_pullup_mode>;
	template <typename T> inline constexpr auto is_output_mode_v = core::is_same_v<T, output_mode>;
	template <typename T> inline constexpr auto is_correct_mode_v = is_input_mode_v<T> || is_input_pullup_mode_v<T> || is_output_mode_v<T>;

} /// !namespace uno

#endif /// !defined(BASIC_TYPES_H_FOR_THE_ARDUINO_UNO_PROJECT)
