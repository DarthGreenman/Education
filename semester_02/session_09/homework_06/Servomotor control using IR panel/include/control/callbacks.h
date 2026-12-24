/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief Менеджер событий.
 *
 */

#ifndef TABLE_OF_POINTER_TO_CALLBACK_FUNCTION_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define TABLE_OF_POINTER_TO_CALLBACK_FUNCTION_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

#include <array.h>
#include <common.h>
#include <declare_enum.h>

#if defined(_MSC_VER)
#include <cassert>
#elif defined(__GNUC__) || defined(__clang__)
#include <assert.h>
#endif

namespace control {
	/**
	* @brief Менеджер событий.
	*
	* Семантика менеджера опирается на знание о том, что события представлены
	* типом перечисление с автоопределением значения его члена, начиная с нуля.
	* Все события генерируются макросом, однообразно. Событие представлено
	* удобочитабельным именем и идентификатором. Идентификатор - целочисленное
	* значение, которое легко можно получить путем приведения к базовому
	* типу перечисления.
	*
	* @tparam T тип события
	*/
	template <typename T>
	class event_manager {
		using event_type = T;
		using enum_type = core::enumerator_type_t<event_type>;

	public:
		using pointer_to_callback_function = void (*)();   /**< тип указателя на функцию обработчик */
		/**
		 * Создает статический массив указателей обработчиков событий. Размер
		 * массива определяется на этапе компиляции, он равен количеству
		 * событий.
		 */
		constexpr event_manager() = default;
		event_manager(const event_manager&) = default;
		event_manager(event_manager&&) = default;
		~event_manager() = default;

		event_manager& operator=(const event_manager&) = default;
		event_manager& operator=(event_manager&&) = default;

		/**
		 * @brief Добавляет указатель обработчика.
		 *
		 * Функция сохраняет указатель в элементе с индексом идентификатора события,
		 * если указатель валидный, невалидный указатель не сохраняется. В режиме
		 * отладки будет вызвано утверждение:
		 * @attention "Обработчик должен быть допустимым указателем на функцию."
		 *
		 * @param event [in] событие обработчика
		 * @param call  [in] указатель обработчика
		 */
		void add(event_type event, pointer_to_callback_function call) noexcept {
			assert(call && "Handler should be a valid function pointer.");
			if(const auto id = static_cast<enum_type>(event);
				call != nullptr && !_events[id]) { _events[id] = call; }
		}

		/**
		 * @brief Возвращает указатель обработчика.
		 *
		 * Функция возвращает указатель согласно идентификатору события. Если
		 * для данного события не был добавлен обработчик, будет возвращен
		 * nullptr, а режиме отладки будет вызвано утверждение:
		 * @attention "Неизвестный идентификатор события."
		 *
		 * @param event [in] cобытие обработчика
		 * @return           указатель обработчика или nullptr
		 */
		[[nodiscard]] FORCEINLINE pointer_to_callback_function call(event_type event) const
			noexcept {
			const auto id = static_cast<enum_type>(event);
			const auto is_valid = id >= 0 && id < number_of_events;

			assert(is_valid && "Unknown event identifier.");
			return is_valid ? _events[id] : nullptr;
		}

	private:
		static constexpr auto number_of_events = core::enumerator_count_v<event_type>;  /**< количество событий */
		core::array<pointer_to_callback_function, number_of_events> _events{};          /**< контейнер событий */

	};

} /// !namespace control

#endif /// !defined(TABLE_OF_POINTER_TO_CALLBACK_FUNCTION_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

