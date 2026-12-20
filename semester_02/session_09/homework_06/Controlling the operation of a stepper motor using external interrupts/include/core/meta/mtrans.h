/**
 * @file
 *
 * SPDX-License-Identifier: MIT
 * SPDX-FileCopyrightText: 2026 Dmitriy Kostuychenko
 *
 * @brief [meta.trans]
 *
 */

#ifndef MTRANS_H_FOR_THE_COMPONENT_LIBRARY_PROJECT
#define MTRANS_H_FOR_THE_COMPONENT_LIBRARY_PROJECT

namespace core {

	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T> struct remove_cv { using type = T; };
		template<typename T> struct remove_cv<const T> { using type = T; };
		template<typename T> struct remove_cv<volatile T> { using type = T; };
		template<typename T> struct remove_cv<const volatile T> { using type = T; };
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief    Предоставляет тип, который аналогичен типу T, за исключением
	 *           того, что из него удалены cv-квалификаторы.
	 * @tparam T тип, возможно с cv-квалификаторами, или ссылочный
	 */
	template<typename T>
	using remove_cv_t = typename helper::remove_cv<T>::type;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T> struct remove_reference { using type = T; };
		template<typename T> struct remove_reference<T&> { using type = T; };
		template<typename T> struct remove_reference<T&&> { using type = T; };
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief    Предоставляет тип, на который ссылается T.
	 * @tparam T тип, возможно ссылочный, или с cv-квалификаторами
	 */
	template<typename T>
	using remove_reference_t = typename helper::remove_reference<T>::type;


	/**
	 * @brief    Предоставляет тип, на который ссылается T, с удаленными
	 *           cv-квалификаторами.
	 * @tparam T тип, возможно ссылочный, или с cv-квалификаторами
	 */
	template<typename T>
	using pure_type_t = remove_cv_t<remove_reference_t<T>>;


	/**
	 * @brief
	 * @tparam T
	 */
	template<typename T> struct add_rvalue_reference { using type = T&&; };
	template<> struct add_rvalue_reference<void> { using type = void; };


	/* declval не создаёт объект типа T. Он лишь позволяет компилятору
	 * рассуждать так, как будто объект этого типа существует. Благодаря этому
	 * можно анализировать выражения и определять их типы без необходимости
	 * конструировать реальные объекты.
	 *
	 * У этой функции нет реализации — есть только объявление. Именно поэтому её
	 * физически нельзя вызвать в выполняемом коде. Если вы попробуете это сделать,
	 * линкер выдаст ошибку undefined reference.
	 *
	 * Напрямую вернуть объект абстрактного класса (или массива) из функции по
	 * значению нельзя. Но вернуть ссылку на него — можно.
	 *
	 * Правило сжатия ссылок (Reference Collapsing). Благодаря возврату T&& и
	 * правилам свёртки ссылок declval формирует выражение той категории
	 * значения, которая соответствует шаблонному параметру T.
	 *
	 * Если передать T, функция вернет T&&.
	 * Если передать T&, то T& && сожмется в обычную lvalue-ссылку T&.
	 *
	 * Главные сценарии использования:
	 * Определение типа результата операций над разными шаблонами.
	 * Классический пример — вычисление общего типа для тернарного оператора или
	 * математического действия.
	 *
	 *      template <typename T, typename U>
	 *      auto add(T a, U b) -> decltype(std::declval<T>() + std::declval<U>())
	 *      { return a + b; }
	 *
	 * Здесь std::declval позволяет компилятору подставить «мнимые» объекты
	 * типов T и U, сложить их и определить итоговый тип, даже если у T или
	 * U нет дефолтных конструкторов.
	 *
	 * Проверка ограничений в SFINAE и Concepts (до C++20) std::declval
	 * активно применяется для* проверки наличия у класса определенного
	 * метода или оператора.
	 *
	 *     template <typename T, typename = void>
	 *     struct has_serialize : std::false_type {};
	 *
	 *     template <typename T>
	 *     struct has_serialize<T, std::void_t<decltype(std::declval<T>().serialize())>>
	 *            : std::true_type {};
	 *
	 * Важные нюансы и ограничения:
	 * Используйте std::declval строго внутри decltype, sizeof, noexcept или
	 * концептов, только в невычисляемом контексте.
	 * Исключение для void: Если передать std::declval<void>(), стандарт
	 * гарантирует, что типом возврата будет просто void, а не void&& (так как
	 * ссылок на void не существует).
	 *
	 */

	 /**
	  * @brief Преобразует любой тип T (который может быть неполным типом)
	  *        в выражение этого типа
	  * @tparam T
	  */
	template<typename T>
	typename add_rvalue_reference<T>::type declval() noexcept;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T> struct make_unsigned;

		template<> struct make_unsigned<signed char> { using type = unsigned char; };
		template<> struct make_unsigned<short int> { using type = unsigned short int; };
		template<> struct make_unsigned<int> { using type = unsigned int; };
		template<> struct make_unsigned<long int> { using type = unsigned long int; };
		template<> struct make_unsigned<long long int> { using type = unsigned long long int; };

		template<> struct make_unsigned<unsigned char> { using type = unsigned char; };
		template<> struct make_unsigned<unsigned short int> { using type = unsigned short int; };
		template<> struct make_unsigned<unsigned int> { using type = unsigned int; };
		template<> struct make_unsigned<unsigned long int> { using type = unsigned long int; };
		template<> struct make_unsigned<unsigned long long int> { using type = unsigned long long int; };
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Предоставляет беззнаковый тип, соответствующего типу T.
	 *
	 * Для каждого фундаментального целочисленного типа предоставляет
	 * соответствующий беззнаковый тип с той же шириной представления.
	 * Для беззнакового типа результатом является сам тип.
	 *
	 * @tparam T фундаментальный целочисленный тип
	 */
	template<typename T>
	using make_unsigned_t = typename helper::make_unsigned<T>::type;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename T> struct make_signed;

		template<> struct make_signed<signed char> { using type = signed char; };
		template<> struct make_signed<short int> { using type = short int; };
		template<> struct make_signed<int> { using type = int; };
		template<> struct make_signed<long int> { using type = long int; };
		template<> struct make_signed<long long int> { using type = long long int; };

		template<> struct make_signed<unsigned char> { using type = signed char; };
		template<> struct make_signed<unsigned short int> { using type = short int; };
		template<> struct make_signed<unsigned int> { using type = int; };
		template<> struct make_signed<unsigned long int> { using type = long int; };
		template<> struct make_signed<unsigned long long int> { using type = long long int; };
	} /// !namespace helper
	/// @endcond

	/**
	 * @brief Предоставляет знаковый тип, соответствующего типу T.
	 *
	 * Для каждого фундаментального целочисленного типа предоставляет
	 * соответствующий знаковый тип с той же шириной представления.
	 * Для знакового типа результатом является сам тип.
	 *
	 * @tparam T фундаментальный целочисленный тип
	 */
	template<typename T>
	using make_signed_t = typename helper::make_signed<T>::type;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template<typename...>
		struct nothing { using type = void; };
	} /// !namespace helper
	/// @endcond

	/**
	* @brief Шаблон для реализации аналога std::void_t в C++17.
	*
	* Независимо от списка переданных типов всегда определяет вложенный тип
	* type = void. Используется исключительно в SFINAE-проверках.
	* @tparam T список типов, для которых определяется void_t
	*/
	template<typename... T>
	using void_t = typename helper::nothing<T...>::type;


	/// @cond HIDE_ENUM_BRIEF
	namespace helper {
		template <bool B, typename T = void> struct enable_if {};
		template <typename T> struct enable_if<true, T> { using type = T; };
	} /// !namespace helper
	/// @endcond

	/**
	* @brief Выполняет условную компиляцию.
	*
	* Метафункция использует SFINAE, в частности для условного удаления
	* функций из набора кандидатов на основе признаков типов, что позволяет
	* создавать отдельные перегрузки функций или специализации на основе
	* различных признаков типов.
	*
	* @tparam B логическое значение, определяющее включать или исключать код
	* @tparam T тип, который будет использоваться, если B истинно
	*/
	template <bool B, typename T = void>
	using enable_if_t = typename helper::enable_if<B, T>::type;


} /// !namespace core

#endif /// !defined(MTRANS_H_FOR_THE_COMPONENT_LIBRARY_PROJECT)

