/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief Некоторые полезные алгоритмы.
 *
 */

#ifndef ALGORITHMS_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define ALGORITHMS_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <abs.h>
#include <common.h>
#include <fixed_point.h>
#include <interfaces_traits_math.h>
#include <log.h>
#include <mcat.h>
#include <mcomp.h>
#include <mrel.h>
#include <mselect.h>
#include <numeric_limits.h>
#include <utility.h>


#if defined(_MSC_VER)
#include <cmath>
#include <cstdint>
#elif defined(__GNUC__) || defined(__clang__)
#include <math.h>
#include <stdint.h>
#endif


namespace math {
	/**
	 * @brief Выполняет декомпозицию целого числа в массив элементов типа T.
	 *
	 * Функция принимает 32-битное целое число и декомпозирует его на массив
	 * элементов типа T, используя битовые смещения, указанные в параметрах
	 * шаблона. Каждый элемент массива получается путем сдвига числа на
	 * соответствующее количество бит и применения маски для извлечения нужного
	 * значения.
	 *
	 * @tparam T     тип элемента массива
	 * @tparam N     количество битовых смещений, которые использоваться для
	 *               декомпозиции числа, оно зависит от типа; значение каждого
	 *               N указывает, на сколько бит нужно сдвинуть число, чтобы
	 *               получить соответствующий элемент массива
	 *
	 * @param value [in] 32-битное целое число
	 * @param mask  [in] маска, которая будет использоваться для извлечения
	 *                   значений из числа.
	 *
	 * @return  возвращает обертку для массива элементов типа T, содержащую
	 *          массив значений.
	 */
	template <typename T, uint64_t... N,
		typename = core::enable_if_t<core::is_integral_v<T>&& core::is_unsigned_v<T>>>
	[[nodiscard]] FORCEINLINE constexpr auto decompose(uint32_t value, uint8_t mask) noexcept {
		static_assert((((!(N % 1) && core::is_same_v<T, uint8_t>) || (!(N % 4) && core::is_same_v<T, uint16_t>)) && ...),
			"The offset (N) for uint8_t type values must be a multiple of one, and for uint16_t types "
			"it must be a multiple of four.");
		static_assert(((N <= core::numeric_limits<T>::width) && ...), "Each N must be < number of bits in T.");

		auto decomposing = [&](uint8_t shift) { return static_cast<T>((value >> shift) & mask); };
		return core::wrapper_for_array<T, sizeof...(N)>{ decomposing(N)... };
	}

	/**
	 * @brief
	 * @tparam T
	 */
	template<typename T>
	struct calculate_fraction {
	private:
		static_assert(has_static_antecedent_v<T>, "T must provide static constexpr antecedent.");
		static_assert(has_static_consequent_v<T>, "T must provide static constexpr consequent.");
		static constexpr auto num = abs_v<T::antecedent>;
		static constexpr auto den = T::consequent;
	public:
		static constexpr auto value = []() noexcept {
			//core::pure_type_t<decltype(num)> fraction{};
			//while(num * exp(2, fraction) < den) { ++fraction; }
			return lb<num> -lb<den>;
		}();
	};

	/**
	 * @brief Структура реализует алгоритм вычисления температуры.
	 *
	 * @cond HIDE_ENUM_BRIEF
	 * Специализации данного шаблона реализуют различные математические модели,
	 * связывающие измеренное сопротивление термистора с его температурой.
	 *
	 * Входной величиной температурного алгоритма является сопротивление:
	 *
	 *                         Rt
	 *                  ratio = ──
	 *                         R0
	 *
	 * где:
	 *     Rt — текущее сопротивление термистора;
	 *     R0 — сопротивление термистора при опорной температуре T0.
	 *
	 * Нормированное сопротивление является безразмерной величиной и позволяет
	 * отделить электрическую часть измерения от конкретной модели термистора.
	 * @endcond
	 *
	 * @tparam Cs пакет коэффициентов, определяющих используемую математическую
	 *            модель
	 */
	template<auto... Cs>
	struct temperature_calculation;

	/**
	 * @brief Специализация для расчёта температуры по уравнению Стейнхарта-Харта.
	 *
	 * @cond HIDE_ENUM_BRIEF
	 * Уравнение Стейнхарта-Харта связывает сопротивление термистора с его
	 * температурой через полином третьей степени. Классическая форма уравнения:
	 *
	 *                  1
	 *                  ── = A + B·ln(Rt) + C·ln³(Rt)
	 *                  T
	 *
	 * Для работы непосредственно с нормированным сопротивлением ratio = Rt / R0
	 * уравнение может быть преобразовано соответствующим образом.
	 * @endcond
	 *
	 * @tparam A Коэффициент A.
	 * @tparam B Коэффициент B.
	 * @tparam C Коэффициент C.
	 */
	template<auto A, auto B, auto C>
	struct temperature_calculation<A, B, C> {};

	/**
	 * @brief Специализация для расчёта температуры по Beta equation.
	 *
	 * @cond HIDE_ENUM_BRIEF
	 * Используется уравнение:
	 *
	 *                    1       1       1
	 *                    ── =    ─── +   ── · ln(Rt / R0)
	 *                    T       T0      B
	 *
	 * где:
	 *
	 *     T  — абсолютная температура в Кельвинах;
	 *     T0 — абсолютная опорная температура в Кельвинах;
	 *     B  — Beta coefficient термистора;
	 *     Rt — текущее сопротивление термистора;
	 *     R0 — сопротивление термистора при температуре T0.
	 *
	 * Поскольку voltage_divider уже вычисляет нормированное сопротивление:
	 *
	 *                    Rt
	 *             ratio = ──
	 *                    R0
	 *
	 * температурный алгоритм непосредственно принимает ratio.
	 *
	 * Последовательность вычислений:
	 *
	 *     1. ratio = Rt / R0
	 *     2. L = ln(ratio)
	 *     3. inverse_temperature = 1 / T0 + L / B
	 *     4. T = 1 / inverse_temperature
	 *     5. temperature_C = T - 273.15
	 * @endcond
	 *
	 * @tparam B  Beta coefficient конкретного термистора
	 *
	 * @note
	 * В технической документации термистора коэффициент B обычно указывается
	 * в Кельвинах. Опорная температура T0 задаётся в градусах Цельсия только
	 * для удобства конфигурации и перед вычислением переводится в Кельвины.
	 */
	template<auto B>
	struct temperature_calculation<B> {
		static_assert(core::is_arithmetic_integer_v<decltype(B)>, "Only integer types are supported.");
		static_assert(B > 0, "The Beta coefficient should at least be positive, and moreover "
			"correspond to the value specified in the technical description of the element.");

		[[nodiscard]] FORCEINLINE auto operator()(float ratio) const noexcept {
			static constexpr float reference_temperature{ 25.00f }; /**< Опорная температура R0 для Beta - модели, °C. */
			static constexpr float kelvin_offset{ 273.15f };        /**< 0 град.Цельсия = 273.15 град. Кельвина. */
			return 1.0f /
				(1.0f /
					(reference_temperature + kelvin_offset) +
					logf(ratio) / B
				) -
				kelvin_offset;
		}
	};

	/**
	 * @brief Вычисляет значение скорости звука.
	 * @param [in] temperature температура окружающего воздуха в градусах Цельсия
	 * @return                 значение в м/с
	 */
	[[nodiscard]] FORCEINLINE constexpr float sonic_speed(float temperature) noexcept {
		using fixed_point = core::fixed_point<32, 20, core::signedness::unsigned_type>;
		constexpr fixed_point basic_speed{ 331.5f }; /**< Размерность м/с. */
		constexpr fixed_point coeff{ 0.6f };         /**< Размерность 1/град. Цельсия. */
		const auto speed = basic_speed + coeff * fixed_point{ temperature };
		return speed.restore();
	}

} /// !namespace math

#endif /// !defined(ALGORITHMS_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

