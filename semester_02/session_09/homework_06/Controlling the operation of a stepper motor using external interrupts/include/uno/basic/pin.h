/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef PIN_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define PIN_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <basic_types.h>
#include <mselect.h>
#include <mprim.h>


#if defined(_MSC_VER)
#include <cstdint>
#elif defined(__GNUC__) || defined(__clang__)
#include <stdint.h>
#endif


namespace uno {

	namespace helper {
		/* Проверяет корректность характеристик пина: типа сигнала, режима и номера. */
		template<typename T, typename U, uint8_t Pin, typename = void>
		struct is_correct_pin : core::false_type {};

		/* Для цифровых сигналов допустимыми являются пины 0... 19 для всех режимов. */
		template<typename T, typename U, uint8_t Pin>
		struct is_correct_pin<T, U, Pin, core::enable_if_t<is_digital_signal_v<T>&& is_correct_mode_v<U>>>
			: core::bool_constant<Pin <= 19> {};

		/* Для ШИМ-сигналов - пины 3, 5, 6, 9, 10 и 11 в режиме OUTPUT. */
		template<typename T, typename U, uint8_t Pin>
		struct is_correct_pin<T, U, Pin, core::enable_if_t<is_analog_signal_v<T>&& is_output_mode_v<U>>>
			: core::bool_constant<Pin == 3 || Pin == 5 || Pin == 6 || (Pin >= 9 && Pin <= 11)> {};

		/* Для аналоговых сигналов - пины 14... 19 в режиме INPUT или INPUT_PULLUP. */
		template<typename T, typename U, uint8_t Pin>
		struct is_correct_pin<T, U, Pin, core::enable_if_t<is_analog_signal_v<T> && (is_input_pullup_mode_v<U> || is_input_mode_v<U>)>>
			: core::bool_constant<Pin >= 14 && Pin <= 19> {};
	}

	template<typename T, typename U, uint8_t Pin>
	inline constexpr bool is_correct_pin_v = helper::is_correct_pin<T, U, Pin>::value;

} /// !namespace uno

#endif /// !defined(PIN_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

