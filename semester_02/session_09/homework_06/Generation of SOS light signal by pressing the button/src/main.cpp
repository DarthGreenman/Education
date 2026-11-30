
#include <Arduino.h>
#include <uno.h>

namespace drv {
	using namespace uno;
	button<input_pullup_signal, 12> act{};
	light_emitting_diode<digital_signal, bind<13>> led{};

	/// SOS : ". . .   - - -   . . .       "
	signal_message sos{
		0b0001'0001, 0b0001'0000, /**< точка - пробел 1х */
		0b0001'0001, 0b0001'0000, /**< точка - пробел 1х */
		0b0001'0001, 0b0011'0000, /**< точка - пробел 3х */	
		0b0011'0001, 0b0001'0000, /**< тире  - пробел 1х */
		0b0011'0001, 0b0001'0000, /**< тире  - пробел 1х */
		0b0011'0001, 0b0011'0000, /**< тире  - пробел 3х */
		0b0001'0001, 0b0001'0000, /**< точка - пробел 1х */
		0b0001'0001, 0b0001'0000, /**< точка - пробел 1х */
		0b0001'0001, 0b0111'0000  /**< точка - пробел 7х */	
	};

	using namespace control;
	task act_poll{ &decltype(act)::update, &act };
	scheduler<1> poll{};
}

bool is_send{};

void setup() {
	using namespace drv;

	act.begin();
	led.begin();
	sos.assign(led);

	poll.attach(act_poll, decltype(act)::default_polling_time);

	act.on_pressed([]() {
		(is_send = !is_send) ? sos.start() : sos.stop();
	});
};

void loop() {	
	drv::poll.update();
	drv::sos.send(control::timer::now());
}