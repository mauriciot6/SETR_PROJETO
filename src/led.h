#ifndef LED_H
#define LED_H

#include "fsm.h"   /* needed for enum car_state and enum ped_state */

int  leds_init(void);                    /* configure all pins, returns 0 if OK */
void set_car_leds(enum car_state s);     /* show the car color */
void set_ped_leds(enum ped_state s);     /* show the pedestrian color */
void led_ped_blink_toggle(void);        /* flip the pedestrian green LED (for blinking) */

#endif