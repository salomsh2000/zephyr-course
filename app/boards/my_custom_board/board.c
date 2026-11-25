#include <zephyr/init.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

static int my_custom_board_init(void)
{
	/* Runs before main() */
	printk("Board Initialized\n");

	return 0;
}

SYS_INIT(my_custom_board_init, APPLICATION, 0);
