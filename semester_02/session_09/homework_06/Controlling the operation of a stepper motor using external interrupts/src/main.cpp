#include <Arduino.h>
#include <uno.h>

/*
 * Соберите в симуляторе Wokwi схему, состоящую из:
 * 1. Плата Arduino UNO
 * 2. Шаговогый двигатель.
 * 3. Две кнопки.
 *
 * Подключите кнопки к входам внешних прерываний 0 и 1,
 * выводы 2 и 3 соответственно, а шаговый двигатель —
 * к любым оставшимся выводам платы Arduino UNO.
 *
 * Разработайте программу, которая опрашивает кнопки в
 * подпрограммах обработки внешнего прерывания и управляет
 * состоянием шагового двигателя и направлением его вращения:
 * одна кнопка отвечает за запуск и останов двигателя,
 * вторая — за переключение направления вращения.
 */

namespace dev {
	using namespace uno;

	using ch = a4988_channels;
	stepper_motor_driver<
		200,
		bind<12, ch::enable>,
		bind<11, ch::ms1>,
		bind<10, ch::ms2>,
		bind<9, ch::ms3>,
		bind<8, ch::step>,
		bind<7, ch::dir>
	> motor{};

	constexpr uint8_t launch_button{ 2 };
	constexpr uint8_t direct_button{ 3 };
}

namespace control {
	enum class rotation_speed : uint16_t { slow = 5, fast = 200 }; /**< Пределы частот вращения ротора [об / мин]. */
	inline void on_launch(); /**< Метод on_launch контролирует запуск и остановку. */
	inline void on_direct(); /**< Метод on_direct устанавливает направление вращения. */

	auto launch = [](bool launch) {
		const auto curr_value = launch;

		if(static auto prev_value = !curr_value; curr_value != prev_value)
			prev_value = curr_value;
		return curr_value;
	};

	auto direct = [](bool direction) {
		static auto dir = uno::direction_of_rotation::clockwise;
		const auto curr_value = direction;

		if(static auto prev_value = !curr_value; curr_value != prev_value) {
			prev_value = curr_value;
			dir = curr_value ? uno::direction_of_rotation::clockwise
				: uno::direction_of_rotation::counterclockwise;
			return core::make_pair(dir, true);
		}
		return core::make_pair(dir, false);
	};
}

volatile bool is_launch{};
volatile bool is_clockwise{ true };

void setup() {
	dev::motor.begin();
	dev::motor.microstep(uno::microstepping::sixteenth);
	dev::motor.speed(static_cast<uint16_t>(control::rotation_speed::slow));

	pinMode(dev::launch_button, INPUT_PULLUP);
	pinMode(dev::direct_button, INPUT_PULLUP);

	attachInterrupt(digitalPinToInterrupt(dev::launch_button), control::on_launch, FALLING);
	attachInterrupt(digitalPinToInterrupt(dev::direct_button), control::on_direct, FALLING);
}

void loop() {
	const auto run = control::launch(is_launch);
	if(run) dev::motor.on();
	else dev::motor.off();

	const auto [direct, change] = control::direct(is_clockwise);
	if(change && run) {
		/// В данном случае инерцией пренебрегаем, поэтому
		/// включаем (запускаем) сразу после отключения (остановки).
		dev::motor.off();
		dev::motor.on();
	}

	dev::motor.step(direct, 1);
}

void control::on_launch() { is_launch = !is_launch; }
void control::on_direct() { is_clockwise = !is_clockwise; }

