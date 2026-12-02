/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * brief
 *
 */

#ifndef HAS_CORE_H_THE_COMPONENT_LIBRARY_PROJECT
#define HAS_CORE_H_THE_COMPONENT_LIBRARY_PROJECT

#include <mcat.h>
#include <mselect.h>
#include <mtrans.h>

#include <mhas.h>

namespace core {

	HAS_MEMBER(first, first);   /**< Проверяет наличие публичного поля first. */
	HAS_MEMBER(second, second); /**< Проверяет наличие публичного поля second. */

} /// !namespace core


#endif // !defined(HAS_CORE_H_THE_COMPONENT_LIBRARY_PROJECT)

