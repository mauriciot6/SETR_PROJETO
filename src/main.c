#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/gpio.h>

//#define SLEEP_TIME_MS 500

/*Device tree noodes */
/*#define CAR_RED_NODE    DT_ALIAS(car_red)
#define CAR_YELLOW_NODE DT_ALIAS(car_yellow)
#define CAR_GREEN_NODE  DT_ALIAS(car_green)
#define PED_RED_NODE    DT_ALIAS(ped_red)
#define PED_GREEN_NODE  DT_ALIAS(ped_green)

static const struct gpio_dt_spec leds[] = {
    GPIO_DT_SPEC_GET(CAR_RED_NODE, gpios), 
    GPIO_DT_SPEC_GET(CAR_YELLOW_NODE, gpios),
    GPIO_DT_SPEC_GET(CAR_GREEN_NODE, gpios),
    GPIO_DT_SPEC_GET(PED_RED_NODE, gpios),
    GPIO_DT_SPEC_GET(PED_GREEN_NODE, gpios),
};


static const char *led_names[] = {
    "CAR_RED", "CAR_YELLOW", "CAR_GREEN", "PED_RED", "PED_GREEN"
};
*/

int main(void)
{
    return 0;
}
