#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/gpio.h>

#define SLEEP_TIME_MS 500


static const char *led_names[] = {
    "CAR_RED", "CAR_YELLOW", "CAR_GREEN", "PED_RED", "PED_GREEN"
};

int main(void){
    
int ret;

    for(size_t i = 0; i < ARRAY_SIZE(leds); i++){
        if(!gpio_is_ready_dt(&leds[i])){
            return -1;
        }
        ret = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_INACTIVE);
        if(ret < 0){
            return -1;
        }
    }

    while (1) {
		for(size_t i = 0; i < ARRAY_SIZE(leds); i++){
            printk("Testing %s\n", led_names[i]);
            gpio_pin_set_dt(&leds[i], 1);
            k_msleep(1000);
            gpio_pin_set_dt(&leds[i], 0);
        }
    }
}
