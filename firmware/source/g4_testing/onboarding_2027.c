#include "g4_testing.h"
#if (G4_TESTING_CHOSEN == TEST_ONBOARDING_2027)

#include <stdint.h>

#include "common/phal_G4/gpio/gpio.h"
#include "common/phal_G4/rcc/rcc.h"
#include "common/utils/countof.h"
#include "main.h"


// Hmmm... something may go here

#include "phal_G4_fdcan.h"
#include "can_library/can_common.h"
#include "common/phal_G4/pin_defs/g474ret6.h"
#include "ONBOARDING_can.h"

#define LED_USER_PORT GPIOA
#define LED_USER_PIN  5


PHAL_GPIO_InitConfig_t gpio_config[] = {
    {LED_USER_PORT, LED_USER_PIN, GPIO_MODE_OUTPUT, GPIO_OUTPUT_PUSH_PULL, GPIO_SPEED_HIGH, GPIO_NO_PULL},
    {FDCAN1_RX, GPIO_ANALOG, 0},
    {FDCAN1_TX, GPIO_ANALOG, 0},
};



void HardFault_Handler();
static uint16_t blink_counter = 0;
// Hmmm... something(s) may go here
static void onboardingTask(void *pvParameters)
{
    uint32_t last_heartbeat_tick = 0;

    while (1)
    {
        uint32_t current_tick = xTaskGetTickCount();

        
        if ((current_tick - last_heartbeat_tick) >= pdMS_TO_TICKS(200))
        {
            last_heartbeat_tick = current_tick;
            CAN_send_heartbeat_onboarding(blink_counter++, 42); // Replace 42 with your favorite number if desired
        }

        
        uint32_t last_rx_time = can_data.daq_onboarding_cmd.last_rx_time;
        uint32_t on_duration = 200;
        uint32_t off_duration = 800;

        if ((current_tick - last_rx_time) > pdMS_TO_TICKS(2500))
        {
           
            on_duration = 200;
            off_duration = 800;
        }
        else
        {
            
            uint32_t raw_amount = can_data.daq_onboarding_cmd.on_amount;
            uint32_t rounded_amount = ((raw_amount + 100) / 200) * 200;
            if (rounded_amount > 1000) rounded_amount = 1000;

            on_duration = rounded_amount;
            off_duration = 1000 - rounded_amount;
        }

        
        if (on_duration > 0)
        {
            PHAL_GPIO_writePin(LED_USER_PORT, LED_USER_PIN, 1);
            vTaskDelay(pdMS_TO_TICKS(on_duration));
        }

        if (off_duration > 0)
        {
            PHAL_GPIO_writePin(LED_USER_PORT, LED_USER_PIN, 0);
            vTaskDelay(pdMS_TO_TICKS(off_duration));
        }
    }
}

int main() {
    // NUCLEO-G474RE does not have an external oscillator so use the internal 16MHz HSI clock
    PHAL_RCC_init(PHAL_RCC_HSI_16MHZ);

    if (!PHAL_GPIO_init(gpio_config, countof(gpio_config))) {
        HardFault_Handler();
    }

    // Hmmm... something(s) may go here
    // Initialize FDCAN1 peripheral
    if (!PHAL_FDCAN_init(&FDCAN1_handle, &ccan_config)) {
        HardFault_Handler();
    }

    
    can_library_init();
    CAN_START_TASKS();

    // Create the onboarding FreeRTOS task
    if (xTaskCreate(onboardingTask, "Onboarding", 256, NULL, 3, &onboarding_task_handle) != pdPASS) {
        HardFault_Handler();
    }

    // Start the FreeRTOS scheduler
    vTaskStartScheduler();

    return 0;

}


void HardFault_Handler() {
    while (1) {
        __asm__("nop");
    }
}

#endif // G4_TESTING_CHOSEN == TEST_ONBOARDING_2027
