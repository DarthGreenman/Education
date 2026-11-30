/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * brief Представление вещественного числа и математического отношения
 *       на этапе компиляции.
 *
 * Шаблон описывает математическое вещественное значение в нормализованной
 * десятичной форме:
 *
 *                     M × 10⁻ᴱ, где:
 *                               M — мантисса;
 *                               E — десятичный показатель степени.
 * Данный тип не хранит состояние во время выполнения программы и не выполняет
 * никаких вычислений. Его единственная задача — предоставить математическое
 * описание константы на этапе компиляции.
 *
 * В отличие от fixed_point, данный тип ничего не говорит о способе хранения
 * числа в памяти. Он описывает исключительно само значение, которое в
 * дальнейшем может быть преобразовано в любое необходимое представление.
 *
 * Основные области применения:
 *    • описание физических констант;
 *    • задание коэффициентов алгоритмов;
 *    • описание допустимой погрешности вычислений;
 *    • выбор параметров fixed_point;
 *    • использование в других compile-time вычислениях.
 *
 * Шаблон преобразует произвольный тип, описывающий числовое значение, в
 * универсальное математическое отношение:
 *
 *                  antecedent : consequent
 *
 * Использование терминов "antecedent" (предыдущий член отношения) и "consequent"
 * (последующий член отношения) выбрано сознательно. Они отражают математическое
 * понятие отношения и не ограничивают его трактовкой исключительно как дроби.
 * Дробь является лишь одним из способов интерпретации отношения.
 *
 * Однако многие математические объекты естественным образом выражаются именно
 * через отношение величин, поэтому библиотека использует более общее
 * математическое понятие. Для типа real_number<M, E> отношение строится следующим
 * образом:
 *
 *                        M : 10ᴱ
 *
 * что эквивалентно значению
 *
 *                        M / 10ᴱ
 *
 * при интерпретации отношения как дроби.
 * Для real_number<M,E>: antecedent : consequent = M : 10ᴱ.
 *
 * Благодаря этому алгоритмы библиотеки могут работать исключительно с
 * отношениями, не завися от конкретного способа представления исходных
 * числовых данных.
 *
 * Для использования в алгоритмах тип T обязан предоставить:
 *
 *    • static constexpr mantissa;
 *    • static constexpr exponent.
 */

#ifndef REAL_NUMBER_H_FOR_COMPONENT_LIBRARY_PROJECT
#define REAL_NUMBER_H_FOR_COMPONENT_LIBRARY_PROJECT

#include <mcomp.h>
#include <abs.h>
#include <exp.h>
#include <interfaces_traits_math.h>


namespace math {
	/**
	 * brief     Представление вещественного числа на этапе компиляции.
	 * @tparam M мантисса числа
	 * @tparam E десятичный показатель степени
	 */
	template<auto M, auto E>
	struct real_number {
		static_assert(core::is_arithmetic_integer_v<decltype(M)>, "Mantissa M must be an integer type.");
		static_assert(core::is_arithmetic_integer_v<decltype(E)>, "Exponent M must be an integer type.");

		static constexpr auto mantissa = M; /**< Мантисса десятичного представления числа. */
		static constexpr auto exponent = E; /**< Десятичный показатель степени, значение интерпретируется как: mantissa × 10⁻ᵉˣᵖᵒⁿᵉⁿᵗ */
	};


	/**
	* @brief    Представление математического отношения на этапе компиляции.
	* @tparam T тип, описывающий вещественное значение
	*/
	template<typename T>
	struct ratio {
		static_assert(has_static_mantissa_v<T>, "T must provide static constexpr mantissa.");
		static_assert(has_static_exponent_v<T>, "T must provide static constexpr exponent.");

		static constexpr auto antecedent = T::mantissa;                   /**< Первый член отношения. */
		static constexpr auto consequent = exp_v<10, abs_v<T::exponent>>; /**< Первый член отношения. */
	};

} /// !namespace core

#endif /// !defined(REAL_NUMBER_H_FOR_COMPONENT_LIBRARY_PROJECT)
