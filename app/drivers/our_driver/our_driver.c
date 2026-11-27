#define DT_DRV_COMPAT our_driver

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>

struct our_driver_config {
	struct gpio_dt_spec led; 
};

/* sensor_sample_fetch() -> turn the LED on */
static int our_driver_sample_fetch(const struct device *dev, enum sensor_channel chan)
{
	const struct our_driver_config *cfg = dev->config;

	ARG_UNUSED(chan);

	return gpio_pin_set_dt(&cfg->led, 1);
}

/* sensor_channel_get() -> turn the LED off
 * val->val1 reports the state the LED had before: 1 = was on, 0 = was off
 */
static int our_driver_channel_get(const struct device *dev, enum sensor_channel chan,
				  struct sensor_value *val)
{
	const struct our_driver_config *cfg = dev->config;
	int state;

	ARG_UNUSED(chan);

	state = gpio_pin_get_dt(&cfg->led);
	if (state < 0) {
		return state;
	}

	val->val1 = state;
	val->val2 = 0;

	return gpio_pin_set_dt(&cfg->led, 0);
}

static DEVICE_API(sensor, api_iomico_lecture) = {
	.sample_fetch = our_driver_sample_fetch,
	.channel_get = our_driver_channel_get,
};

/* Runs once at boot, before main() */
static int our_driver_init(const struct device *dev)
{
	const struct our_driver_config *cfg = dev->config;

	if (!gpio_is_ready_dt(&cfg->led)) {
		return -ENODEV;
	}

	/* Make the pin an output and start with the LED off */
	return gpio_pin_configure_dt(&cfg->led, GPIO_OUTPUT_INACTIVE);
}

/* One config instance and one device for each enabled our,driver node */
#define OUR_DRIVER_DEFINE(inst)                                                          \
	static const struct our_driver_config our_driver_config_##inst = {               \
		.led = GPIO_DT_SPEC_INST_GET(inst, led_gpios),                           \
	};                                                                               \
                                                                                         \
	SENSOR_DEVICE_DT_INST_DEFINE(inst, our_driver_init, NULL, NULL,                  \
				     &our_driver_config_##inst, POST_KERNEL,              \
				     CONFIG_SENSOR_INIT_PRIORITY, &api_iomico_lecture);

DT_INST_FOREACH_STATUS_OKAY(OUR_DRIVER_DEFINE)
