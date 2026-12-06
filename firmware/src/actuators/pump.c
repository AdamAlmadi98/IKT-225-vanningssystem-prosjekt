#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

#include "actuators/pump.h"

LOG_MODULE_REGISTER(pump, LOG_LEVEL_INF);

#define ZEPHYR_USER DT_PATH(zephyr_user)

/* DFRobot TB6612FNG-kort: DIR velger retning, PWM høy = motoren går */
static const struct gpio_dt_spec dir = GPIO_DT_SPEC_GET(ZEPHYR_USER, pump_dir_gpios);
static const struct gpio_dt_spec pwm = GPIO_DT_SPEC_GET(ZEPHYR_USER, pump_pwm_gpios);

/* DFRobot DRI0044. Retning som i DFRobots eksempel (DIR høy).
 * Går pumpen feil vei: sett til 0, eller bytt ledningene på M1+ og M1- */
#define PUMP_DIRECTION 1

static bool ready;

int pump_init(void)
{
	if (!gpio_is_ready_dt(&dir) || !gpio_is_ready_dt(&pwm)) {
		LOG_ERR("Pumpe-GPIO ikke klar");
		return -ENODEV;
	}
	/* PWM starter lav = pumpen er av */
	int err = gpio_pin_configure_dt(&pwm, GPIO_OUTPUT_INACTIVE);
	if (err) {
		return err;
	}
	err = gpio_pin_configure_dt(&dir, PUMP_DIRECTION ? GPIO_OUTPUT_ACTIVE : GPIO_OUTPUT_INACTIVE);
	if (err) {
		return err;
	}
	ready = true;
	return 0;
}

void pump_set(bool on)
{
	if (!ready) {
		return;
	}
	gpio_pin_set_dt(&pwm, on ? 1 : 0);
	LOG_INF("Pumpe %s", on ? "PÅ" : "AV");
}
