#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/shell/shell.h>

/* Extension API: our_driver_set_on_count(), our_driver_get_on_count() */
#include <our_driver.h>

/* Allowed range for "sensor set <value>" */
#define OUR_DRIVER_SHELL_SET_MIN 0
#define OUR_DRIVER_SHELL_SET_MAX 1000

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

/* sensor set <value> -> our_driver_set_on_count() */
static int cmd_set(const struct shell *shell, size_t argc, char **argv)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(our_driver0));
    int err = 0;
    long value;
    int ret;

    /* SHELL_CMD_ARG(..., 2, 0) already rejects a wrong count; this is a backup */
    if (argc != 2) {
        shell_error(shell, "Missing value. Usage: sensor set <%d-%d>",
                    OUR_DRIVER_SHELL_SET_MIN, OUR_DRIVER_SHELL_SET_MAX);
        return -EINVAL;
    }

    /* Signed parse, so "-1" is caught by the range check */
    value = shell_strtol(argv[1], 10, &err);
    if (err != 0) {
        shell_error(shell, "Invalid number: %s", argv[1]);
        return -EINVAL;
    }

    if (value < OUR_DRIVER_SHELL_SET_MIN || value > OUR_DRIVER_SHELL_SET_MAX) {
        shell_error(shell, "%ld out of range (%d-%d)", value,
                    OUR_DRIVER_SHELL_SET_MIN, OUR_DRIVER_SHELL_SET_MAX);
        return -ERANGE;
    }

    ret = our_driver_set_on_count(dev, (uint32_t)value);
    if (ret < 0) {
        shell_error(shell, "set_on_count failed: %d", ret);
        return ret;
    }

    shell_print(shell, "on_count set to %ld", value);
    return 0;
}

/* sensor get -> our_driver_get_on_count() */
static int cmd_get(const struct shell *shell, size_t argc, char **argv)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(our_driver0));
    uint32_t count;
    int ret;

    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    ret = our_driver_get_on_count(dev, &count);
    if (ret < 0) {
        shell_error(shell, "get_on_count failed: %d", ret);
        return ret;
    }

    shell_print(shell, "on_count: %u", count);
    return 0;
}


SHELL_STATIC_SUBCMD_SET_CREATE(sensor_cmds,
    SHELL_CMD_ARG(fetch, NULL, "Call Fetch", cmd_fetch, 1, 0),
    SHELL_CMD_ARG(read, NULL, "Call Sensor Channel Get", cmd_read, 1, 0),
    SHELL_CMD_ARG(info, NULL, "Call Info", cmd_info, 1, 0),
    /* 2 mandatory = "set" + <value>, 0 optional */
    SHELL_CMD_ARG(set, NULL, "Set LED on-count: set <0-1000>", cmd_set, 2, 0),
    SHELL_CMD_ARG(get, NULL, "Get LED on-count", cmd_get, 1, 0),
    SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensor, &sensor_cmds, "Our driver shell commands", NULL);

