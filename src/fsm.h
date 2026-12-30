#ifndef FSM_H
#define FSM_H

#include <stdint.h>         /*library for the use of uint32_t*/

/*States Times(ms)*/
#define T_BOOT 1000
#define T_GREEN_C 3000
#define T_GREEN_C_REQUEST 2000
#define T_YELLOW_C 2000
#define T_SAFE 1000
#define T_GREEN_P 3000
#define T_BLINK_P 2000
#define T_SAFE_2 1000
/*T_RED_C = T_GREEN_P + T_BLINK_P*/

enum car_state{
    C_GREEN,
    C_YELLOW,
    C_RED,
};

enum ped_state{
    P_GREEN,
    P_BLINK,
    P_RED,
};

enum traffic_state{
    BOOT,
    CARS_GO,
    CARS_WARN,
    SAFE,
    PEDS_GO,
    PEDS_BLINK,
    SAFE_2,
};

/*Functions*/

/*Function to know the led color for the cars*/
enum car_state car_led_color(enum traffic_state s);

/*Function to know the led color for the pedestrians*/
enum ped_state ped_led_color(enum traffic_state s);

/*Function to write log information*/
const char *car_log(enum car_state s);
const char *ped_log(enum ped_state s);

/*Function to know the duration time state*/
uint32_t duration_state_ms(enum traffic_state s);

/*Function to know the next state*/
enum traffic_state next_state(enum traffic_state s);

#endif