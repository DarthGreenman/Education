#include <Arduino.h>
#include <Servo.h>
#include <IRremote.hpp>
#include <uno.h>

/*
 * Соберите в симуляторе Wokwi схему, состоящую из:
 * - платы Arduino UNO,
 * - сервопривода,
 * - приёмника ИК,
 * - жидкокристаллического индикатора,
 * - пульта ИК.
 * Подключите сервопривод к любому выводу, поддерживающему формирование
 * ШИМ сигнала, а остальные элементы — к оставшимся свободным выводам.
 * Пульт ИК не подключается.
 *
 * Разработайте программу, которая управляет углом поворота сервопривода
 * с помощью ИК пульта. Использовать кнопки:
 * - от «0» до «9» для ввода значения угла,
 * - кнопку «С» для отмены ввода при ошибке,
 * - кнопку «PLAY» — для заверешения ввода.
 * На жидкокристаллическом индикаторе отображать процесс ввода нового угла.
 * На привод информация о новом угле должна передаваться только после нажатия
 * на кнопку «PLAY».
 *
 */

namespace context {
	/**
	 * @brief Абстракция геометрического угла.
	 * 
	 * Значение угла формируется последовательнным вводом разрядов числа и
	 * операциями инкремента и декремента с нестадтарной сематкой для данных
	 * методов. Поэтому инкремент и декремент не представлен операторами ++ и --,
	 * дабы не вводить клиента в заблуждение.
	 * 
	 * @tparam Min минимальное значение
	 * @tparam Max максимальное значение
	 */
	template<int16_t Min, int16_t Max>
	class angle {
	public:
		void append(int16_t value) noexcept {
			if(const auto temp = _value * 10U + value; temp <= Max)
				_value = temp;
		}
		void increment() noexcept {
			if(auto temp = _value; ++temp <= Max)
				_value = temp;
		}
		void decrement() noexcept {
			if(auto temp = _value; --temp >= Min)
				_value = temp;
		}
		void clear() noexcept { _value = 0; }
		[[nodiscard]] auto value() const noexcept { return _value; }

	private:
		int16_t _value{};
	};
}

namespace dev {
	using namespace uno;
	using reg = hd44780::registers;
	liquid_crystal_display<
		bind<13, reg::rs>, bind<12, reg::e>,
		bind<11, reg::d0>, bind<10, reg::d1>, bind<9, reg::d2>, bind<8, reg::d3>,
		bind<7, reg::d4>, bind<6, reg::d5>, bind<5, reg::d6>, bind<4, reg::d7>
	> display{};

	Servo arm{};
	constexpr uint8_t receive_pin{ 2 };
}

context::angle<0, 180> angle{};
/**
 * @brief Обработчик комманд ИК-передатчика. 
 * 
 * @note Для читаемости передаю комманду через параметр, хотя
 *       можно воспользоваться "видимостью" глобальной переменной.
 * 
 * @param command посылаемая команда
 */
void handler(uint16_t command);
auto to_display = [](){
	using namespace dev;
	display.clear();
	display.set_cursor(0, 0);
	display.write("Enter angle:");
	display.write(angle.value(), 4);
};

void setup() {
	dev::display.begin();
	to_display();

	dev::arm.attach(3);
	dev::arm.write(0);
	IrReceiver.begin(dev::receive_pin);
}

void loop() {
	if(IrReceiver.decode()) {
		handler(IrReceiver.decodedIRData.command);
		to_display();
		IrReceiver.resume();
	}
}

void handler(uint16_t command) {
	switch(command) {
		case 104:   /// 0
			angle.append(0);
			break;
		case 48:    /// 1
			angle.append(1);
			break;
		case 24:    /// 2
			angle.append(2);
			break;
		case 122:   /// 3
			angle.append(3);
			break;
		case 16:    /// 4
			angle.append(4);
			break;
		case 56:    /// 5
			angle.append(5);
			break;
		case 90:    /// 6
			angle.append(6);
			break;
		case 66:    /// 7
			angle.append(7);
			break;
		case 74:    /// 8
			angle.append(8);
			break;
		case 82:    /// 9
			angle.append(9);
			break;
		case 176:   /// C
			angle.clear();
			break;
		case 168:   /// PLAY
			dev::arm.write(angle.value());
			angle.clear();
			break;
		case 2:     /// +
			angle.increment();
			break;
		case 152:   /// -
			angle.decrement();
			break;
		default:
			break;
	}
}


