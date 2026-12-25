#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include "led.h"


/*Device tree noodes */
#define CAR_RED_NODE    DT_ALIAS(car_red)
#define CAR_YELLOW_NODE DT_ALIAS(car_yellow)
#define CAR_GREEN_NODE  DT_ALIAS(car_green)
#define PED_RED_NODE    DT_ALIAS(ped_red)
#define PED_GREEN_NODE  DT_ALIAS(ped_green)

#define BLINK_TIME_MS 250

static const struct gpio_dt_spec car_red    = GPIO_DT_SPEC_GET(CAR_RED_NODE, gpios);
static const struct gpio_dt_spec car_yellow = GPIO_DT_SPEC_GET(CAR_YELLOW_NODE, gpios);
static const struct gpio_dt_spec car_green  = GPIO_DT_SPEC_GET(CAR_GREEN_NODE, gpios);
static const struct gpio_dt_spec ped_red    = GPIO_DT_SPEC_GET(PED_RED_NODE, gpios);
static const struct gpio_dt_spec ped_green  = GPIO_DT_SPEC_GET(PED_GREEN_NODE, gpios);

/*-----------------------------------BLINK TIMER----------------------------------------------------*/
/*timer_blink expiry function*/
static void blink_timer_expiry(struct k_timer *timer){
    gpio_pin_toggle_dt(&ped_green);                 /*toggle the state of green led*/      
}

/*Define and initialize a timer_blink*/
K_TIMER_DEFINE(blink_timer, blink_timer_expiry, NULL);
/*--------------------------------------------------------------------------------------------------*/

static int init_led(const struct gpio_dt_spec *led, const char *name) {
    if (!gpio_is_ready_dt(led)){
        printk("Error: GPIO, %s is not ready\n", name); 
        return -1; 
    }

    int ret = gpio_pin_configure_dt(led, GPIO_OUTPUT_INACTIVE);

    if (ret < 0) { 
        printk("Error %d during configuration %s\n", ret, name); 
        return ret; 

    } 

    return 0; 
}

int leds_init(void) { 
    int ret;

    ret = init_led(&car_red, "CAR_RED"); 
    if (ret < 0) { 
        return ret; 
    }

    ret = init_led(&car_yellow, "CAR_YELLOW"); 
    if (ret < 0) { 
        return ret;
    } 

    ret = init_led(&car_green, "CAR_GREEN"); 
    if (ret < 0) { 
        return ret; 
    } 

    ret = init_led(&ped_red, "PED_RED"); 
    if (ret < 0) { 
        return ret; 
    }

    ret = init_led(&ped_green, "PED_GREEN"); 
    if (ret < 0) { 
        return ret; 
    } 

    return 0; 
}

void set_car_leds(enum car_state s){ 

    switch (s) {
    case C_GREEN:
        gpio_pin_set_dt(&car_red, 0);
        gpio_pin_set_dt(&car_yellow, 0);
        gpio_pin_set_dt(&car_green, 1);
        break;
    case C_YELLOW:
        gpio_pin_set_dt(&car_red, 0);
        gpio_pin_set_dt(&car_yellow, 1);
        gpio_pin_set_dt(&car_green, 0);
        break;
    default: /* C_RED */
        gpio_pin_set_dt(&car_red, 1);
        gpio_pin_set_dt(&car_yellow, 0);
        gpio_pin_set_dt(&car_green, 0);
        break;
    }
}

void set_ped_leds(enum ped_state s){ 
    
    k_timer_stop(&blink_timer);         /*garante que sempre que há uma mudança nos PED LEDS, que o blink_timer começa sempre desligado*/
    
    switch (s) {
    case P_GREEN:
        gpio_pin_set_dt(&ped_red, 0);
        gpio_pin_set_dt(&ped_green, 1);
        break;
    case P_BLINK:
        /* start the blink phase with green ON */
        gpio_pin_set_dt(&ped_red, 0);
        gpio_pin_set_dt(&ped_green, 1);
        
        k_timer_start(&blink_timer, K_MSEC(BLINK_TIME_MS), K_MSEC(BLINK_TIME_MS));      /*timer periodico de 250 ms em 250 ms*/

        break;
    default: /* P_RED */
        gpio_pin_set_dt(&ped_red, 1);
        gpio_pin_set_dt(&ped_green, 0);
        break;
    }
}
