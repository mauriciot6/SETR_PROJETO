#include <zephyr/kernel.h>
#include "fsm.h"
// #include "leds.h"

/*Configure the thread*/
#define STACKSIZE 1024
#define CONTROLLER_THREAD_PRIORITY 5

/*Define the current_state variable to save the current state*/
static enum traffic_state current_state;        

static void 

