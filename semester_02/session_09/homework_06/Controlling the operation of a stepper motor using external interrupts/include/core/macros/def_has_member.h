/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief
 *
 */

#ifndef DEF_HAS_MEMBER_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define DEF_HAS_MEMBER_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <mtrans.h>
#include <preprocessor.h>


 /**
 * @brief Генерирует метафункцию для проверки наличия публичного поля.
 * @param trait    Имя формируемого признака (генерирует has_<trait>_v)
 * @param member   Имя проверяемого поля
 */
#define HAS_MEMBER(trait, member) \
    HAS_MEMBER_IMPL(trait, core::declval<T>().member)


 /**
 * @brief Генерирует метафункцию для проверки наличия публичного статического поля.
 * @param trait    Имя формируемого признака (генерирует has_<trait>_v)
 * @param member   Имя проверяемого поля
 */
#define HAS_STATIC_MEMBER(trait, member) \
     HAS_MEMBER_IMPL(trait, T::member)


#endif /// !defined(DEF_HAS_MEMBER_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

