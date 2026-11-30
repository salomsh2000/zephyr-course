#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>


static int cmd_fetch(const struct shell *shell, size_t argc, char **argv)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(our_driver0));

    if (!device_is_ready(dev)) {
        shell_error(shell, "Device not ready");
        return -ENODEV;
    }

    sensor_sample_fetch(dev);
    shell_print(shell, "Fetch called");
    return 0;
}

static int cmd_read(const struct shell *shell, size_t argc, char **argv)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(our_driver0));

    if (!device_is_ready(dev)) {
        shell_error(shell, "Device not ready");
        return -ENODEV;
    }

    struct sensor_value val;

    sensor_channel_get(dev, SENSOR_CHAN_ALL, &val);
    shell_print(shell, "Read called");
    return 0;
}

static int cmd_info(const struct shell *shell, size_t argc, char **argv)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(our_driver0));

    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    /* Always print the state: "not ready" is useful information too */
    shell_print(shell, "Name:  %s", dev->name);
    shell_print(shell, "Ready: %s", device_is_ready(dev) ? "yes" : "no");

    return 0;
}


SHELL_STATIC_SUBCMD_SET_CREATE(sensor_cmds,
    SHELL_CMD_ARG(fetch, NULL, "Call Fetch", cmd_fetch, 1, 0),
    SHELL_CMD_ARG(read, NULL, "Call Sensor Channel Get", cmd_read, 1, 0),
    SHELL_CMD_ARG(info, NULL, "Call Info", cmd_info, 1, 0),
    SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensor, &sensor_cmds, "Our driver shell commands", NULL);

