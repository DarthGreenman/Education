/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief 
 *
 */

#ifndef EVENTS_H_FOR_THE_ARDUINO_UNO_PROJECT
#define EVENTS_H_FOR_THE_ARDUINO_UNO_PROJECT

#include <declare_enum.h>

namespace core {

	DECLARE_EVENT(button, pressed, released);
	DECLARE_EVENT(movement, center, left, right, up, down);
	DECLARE_EVENT(key, up, down, hold);
	DECLARE_EVENT(motion, approach, recede);
	DECLARE_EVENT(resistance, change, decreased, increased);
	
} /// !namespace core

#endif /// !defined(EVENTS_H_FOR_THE_ARDUINO_UNO_PROJECT)

