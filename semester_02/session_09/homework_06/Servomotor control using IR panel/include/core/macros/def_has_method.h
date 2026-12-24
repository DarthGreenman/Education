/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef DEF_HAS_METHOD_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define DEF_HAS_METHOD_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <mtrans.h>
#include <preprocessor.h>


 /**
 * @brief Генерирует метафункцию для проверки наличия нестатического метода.
 * @param trait    Имя формируемого признака (генерирует has_<trait>_v)
 * @param return_t Ожидаемый тип возвращаемого значения
 * @param method   Имя проверяемого метода
 * @param ...      Список аргументов метода (опционально)
 */
#define HAS_METHOD(trait, return_t, method, ...) \
	HAS_METHOD_IMPL(trait, return_t, core::declval<T>().method(__VA_ARGS__))


 /**
 * @brief Генерирует метафункцию для проверки наличия нестатического
 *        константного метода.
 * @param trait    Имя формируемого признака (генерирует has_<trait>_v)
 * @param return_t Ожидаемый тип возвращаемого значения
 * @param method   Имя проверяемого метода
 * @param ...      Список аргументов метода (опционально)
 */
#define HAS_CONST_METHOD(trait, return_t, method, ...) \
	HAS_METHOD_IMPL(trait, return_t, core::declval<const T>().method(__VA_ARGS__))


 /**
 * @brief Генерирует метафункцию для проверки наличия статического метода.
 * @param trait    Имя формируемого признака (генерирует has_<trait>_v)
 * @param return_t Ожидаемый тип возвращаемого значения
 * @param method   Имя проверяемого метода
 * @param ...      Список аргументов метода (опционально)
 */
#define HAS_STATIC_METHOD(trait, return_t, method, ...) \
	HAS_METHOD_IMPL(trait, return_t, T::method(__VA_ARGS__))


#endif /// !defined(DEF_HAS_METHOD_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

