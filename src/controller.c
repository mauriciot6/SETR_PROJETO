#include <zephyr/kernel.h>
#include "fsm.h"
#include "led.h"

/*Configure the thread*/
#define CONTROLLER_STACKSIZE 1024
#define CONTROLLER_THREAD_PRIORITY 5

/*Define the current_state variable to save the current state*/
static enum traffic_state current_state;        

/*--------------------------------SEMAPHORE----------------------------------------------*/
/*Define binary semaphore*/
K_SEM_DEFINE(state_semaphore, 0, 1);
/*---------------------------------------------------------------------------------------*/

/*-------------------------------STATE TIMER --------------------------------------------*/
/*timer_state expiry function*/
static void state_timer_expiry(struct k_timer *timer){
    k_sem_give(&state_semaphore);               /*add one token (0 -> 1) to wake up the controller thread */
}

/*Define and initialize a timer*/
K_TIMER_DEFINE(state_timer, state_timer_expiry, NULL);
/*--------------------------------------------------------------------------------------------------*/


static void enter_state(enum traffic_state new_state){
    enum car_state car = car_led_color(new_state);
    enum ped_state ped = ped_led_color(new_state);

    /* Set Leds*/
    set_car_leds(car);
    set_ped_leds(ped);

    current_state = new_state;

    /*Log information*/
    if(current_state == BOOT){
        printk("STATE,%u,BOOT\n", k_uptime_get_32());
    }else{
        printk("STATE,%u,%s,%s\n", k_uptime_get_32(), car_log(car), ped_log(ped));
    }

    
}

static void controller_thread(void){
    
    // Check if leds_init() succeeded
    if (leds_init() < 0) {
        printk("ERROR: LED initialization failed\n");
        return;
    }

    enum traffic_state s = BOOT;        // Set the BOOT state as the initialization state

    while(1){
        k_timer_start(&state_timer, K_MSEC(duration_state_ms(s)), K_NO_WAIT);
        enter_state(s);
        // k_msleep(duration_state_ms(s)); antes de usar o timer tinha isto
        k_sem_take(&state_semaphore, K_FOREVER);    /*I use de K_FOREVER, to wait as long as needed*/
        s = next_state(s);
    }
}

/*Define and initialize the controller thread*/
K_THREAD_DEFINE(controller_thread_id, CONTROLLER_STACKSIZE, controller_thread, NULL, NULL, NULL,CONTROLLER_THREAD_PRIORITY, 0, 0);