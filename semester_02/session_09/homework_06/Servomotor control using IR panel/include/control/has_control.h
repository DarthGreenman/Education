/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef HAS_CONTROL_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define HAS_CONTROL_H_FOR_THE_COMPONENT_LIBRARY_PROJECT


#include <def_has_method.h>


#if defined(_MSC_VER)
#include <cstdint>
#elif defined(__GNUC__) || defined(__clang__)
#include <stdint.h>
#endif


namespace control {
	
	HAS_METHOD(invoke, void, invoke);          /**< Проверяет наличие нестаческого метода void invoke(). */
	HAS_STATIC_METHOD(start, void, start);     /**< Проверяет наличие стаческого метода void start(). */
	HAS_STATIC_METHOD(is_tick, bool, is_tick); /**< Проверяет наличие стаческого метода bool is_tick(). */
	HAS_STATIC_METHOD(now, uint32_t, now);     /**< Проверяет наличие стаческого метода uin32_t now(). */

} /// !namespace core

#endif /// !defined(HAS_CONTROL_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)


