#include "fsm.h"

enum car_state car_led_color(enum traffic_state s){
    
    switch(s){
        case CARS_GO:
            return C_GREEN;
        case CARS_WARN:
            return C_YELLOW;
        default:
            return C_RED;    
    }
}

enum ped_state ped_led_color(enum traffic_state s){
    
    switch(s){
        case PEDS_GO:
            return P_GREEN;
        case PEDS_BLINK:
            return P_BLINK;
        default:
            return P_RED;    
    }
}

const char *car_log(enum car_state s){

    switch(s){
        case C_GREEN:
            return "C_GREEN";
        case C_YELLOW:
            return "C_YELLOW";
        default:
            return "C_RED";    
    }
}

const char *ped_log(enum ped_state s){

    switch(s){
        case P_GREEN:
            return "P_GREEN";
        case P_BLINK:
            return "P_BLINK";
        default:
            return "P_RED";    
    }
}

uint32_t duration_state_ms(enum traffic_state s){

    switch(s){
        case BOOT:
            return T_BOOT;
        case CARS_GO:
            return T_GREEN_C;
        case CARS_WARN:
            return T_YELLOW_C;
        case SAFE:
            return T_SAFE;
        case PEDS_GO:
            return T_GREEN_P;
        case PEDS_BLINK:
            return T_BLINK_P;        
        case SAFE_2:
            return T_SAFE_2;
        default:
            return T_BOOT;    
    }
}

enum traffic_state next_state(enum traffic_state s){

    switch(s){
        case BOOT:
            return CARS_GO;
        case CARS_GO:
            return CARS_WARN;
        case CARS_WARN:
            return SAFE;
        case SAFE:
            return PEDS_GO;
        case PEDS_GO:
            return PEDS_BLINK;
        case PEDS_BLINK:
            return SAFE_2;
        case SAFE_2:
            return CARS_GO;   
        default:
            return BOOT;                       
    }
}

