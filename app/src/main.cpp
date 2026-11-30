#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <stdio.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <our_driver.h>


static const struct device *const led_sensor = DEVICE_DT_GET(DT_NODELABEL(our_driver0));

//#define SLEEP_TIME_MS 1000
/* The devicetree node identifier for the "led0" alias. */
//#define LED_NODE DT_NODELABEL(green_led_2)
//#define LED_NODE DT_ALIAS(app_led)

//static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
    /* struct sensor_value val;

    if (!device_is_ready(led_sensor)) {
    return 0;   // init failed
} */

    /* while (1) {
        sensor_sample_fetch(led_sensor);                         // LED on (on_count++)

        /* Extension API: read the counter from the driver's data struct */
       /*  uint32_t count;
        if (our_driver_get_on_count(led_sensor, &count) < 0) {
            LOG_ERR("get_on_count failed");
            return 0;
        } */
       /*  LOG_INF("LED ON,  count: %u", count);                   // printed as the LED lights up
        k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);

        sensor_channel_get(led_sensor, SENSOR_CHAN_ALL, &val);   // LED off
        LOG_INF("LED OFF");                                      // printed as the LED goes dark
        k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS); */

        /* Extension API: change the counter in the driver's data struct */
        /* if (count >= 5) {
            if (our_driver_set_on_count(led_sensor, 0) < 0) {
                LOG_ERR("set_on_count failed");
                return 0;
            }
            LOG_INF("Count reset to 0");
        } */
    

    // block for previous task
    /*bool led_state = true;

    if (!gpio_is_ready_dt(&led)) return 0;

    if (gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE) < 0) return 0;

    while (1) {
        if (gpio_pin_toggle_dt(&led) < 0) return 0;

        led_state = !led_state;
        LOG_INF("LED state: %s", led_state ? "ON" : "OFF");
        printf("Hello World! %s\n", CONFIG_BOARD_TARGET);
        k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);
    }*/

    

    return 0;
}
