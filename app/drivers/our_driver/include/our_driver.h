#ifndef OUR_DRIVER_H_
#define OUR_DRIVER_H_

#include <stdint.h>
#include <zephyr/device.h>

#ifdef __cplusplus
extern "C" {
#endif


int our_driver_set_on_count(const struct device *dev, uint32_t count);

int our_driver_get_on_count(const struct device *dev, uint32_t *count);

#ifdef __cplusplus
}
#endif

#endif /* OUR_DRIVER_H_ */