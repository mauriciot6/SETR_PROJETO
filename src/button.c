#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include "button.h"

#define BUTTON_DEBOUNCE_MS 50

/*Configure the thread*/
#define BUTTON_STACKSIZE 1024
#define BUTTON_THREAD_PRIORITY 6            /*lower priority than the controller_thread*/

/* SW0_NODE is the devicetree node identifier for the "sw0" alias */
#define SW0_NODE DT_ALIAS(sw0)
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(SW0_NODE, gpios);

/*--------------------------------SEMAPHORES---------------------------------------------*/
/*Define binary semaphore*/
K_SEM_DEFINE(button_semaphore, 0, 1);       /*given when a request is registered*/

/*Define binary semaphore*/
K_SEM_DEFINE(request_semaphore, 0, 1);      /*given when a request is registered*/
/*---------------------------------------------------------------------------------------*/

/*Define the callback function*/
void button_pressed(const struct device *dev, struct gpio_callback *cb, uint32_t pins){
    k_sem_give(&button_semaphore);      /*dar o sempahore para avisar da interrupção*/
}

static struct gpio_callback button_cb_data;

int button_init(void){                  /*Configure the  button pin, and returns 0 if OK*/
    
    /*Verify if gpio is ready*/
    if(!gpio_is_ready_dt(&button)){
        printk("Error: Button is not ready\n"); 
        return -1;
    }

    /*Configure the pin as input*/
    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0){
        printk("Error configuring the button\n");
        return -1;
    }

    /*Configure the interrupt*/
    ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);

    /*Inicialiaze the static struct gpio_callback avriable*/
    gpio_init_callback(&button_cb_data, button_pressed, BIT(button.pin));

    /* Add the callback function by calling gpio_add_callback()*/
	gpio_add_callback(button.port, &button_cb_data);

    return 0;
}

static bool pedestrian_request_pending;     /*variable to know if there's a request pending*/
static bool is_ped_green;                   /*variable to know if ped green is green*/

K_MUTEX_DEFINE(request_mutex);

static void button_thread(void){
    /*Check if button_init() succeeded*/
    if (button_init() < 0) {
        printk("ERROR: Button initialization failed\n");
        return;
    }

    while(1){
        k_sem_take(&button_semaphore, K_FOREVER);       /*Fica a dormir até o botão ser pressionado*/
        k_msleep(BUTTON_DEBOUNCE_MS);                   /*Wait the debounce time*/
        // debounce code, I´m goingo this later

        printk("EVENT,%u,PEDESTRIAN_BUTTON\n", k_uptime_get_32());
    
        /*Quero registar o pedido incialemnte, uma vez que o botão foi ativo, e para isso não podemos no estágio ped green para registar o pedido*/
        bool canprint = false;       /*inside the while loop, because the cycle must always start as false*/
        
        k_mutex_lock(&request_mutex, K_FOREVER);    /*Lock mutex*/

        if(pedestrian_request_pending == false && is_ped_green == false){
            pedestrian_request_pending = true;
            canprint = true;        
        }

        k_mutex_unlock(&request_mutex);             /*unlock mutex*/

        if(canprint == true){
            printk("EVENT,%u,PEDESTRIAN_REQUEST_PENDING\n", k_uptime_get_32());
            k_sem_give(&request_semaphore);         /*wake up the controller thread*/
        }
    }
}

bool button_remove_request(bool ped_green){

    bool have_request = false;      /*Stores the response that the function will provide to the controller, indicating whether or not there was a request.*/

    k_mutex_lock(&request_mutex, K_FOREVER);   /*lock mutex*/

    is_ped_green = ped_green;       /*Update the information */

    if(pedestrian_request_pending == true && ped_green == true){
        pedestrian_request_pending = false;
        have_request = true;
        k_sem_take(&request_semaphore, K_NO_WAIT);   /*request served, clear the semaphore*/
    }

    k_mutex_unlock(&request_mutex);     /*unlock mutex*/

    return have_request;
}
/*Define and initialize the button thread*/
K_THREAD_DEFINE(button_thread_id, BUTTON_STACKSIZE, button_thread, NULL, NULL, NULL, BUTTON_THREAD_PRIORITY, 0, 0);