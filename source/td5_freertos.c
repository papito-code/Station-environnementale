#include <stdint.h>

#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_gpio.h"
#include "fsl_port.h"

#include "FreeRTOS.h"
#include "task.h"

static void Task_LED(void *pvParameters)
{
    (void)pvParameters;

    for (;;)
    {
        /* Inverse l'état de la composante rouge de la LED RGB.  */
        LED_RED_TOGGLE();

        /*
         * La tâche LED devient Blocked pendant environ 500 ms.
         * Une autre tâche peut alors utiliser le processeur.
         */
        vTaskDelay(pdMS_TO_TICKS(500U));
    }
}
static void Task_Message(void *pvParameters)
{
    uint32_t compteur = 0U;

    (void)pvParameters;

    for (;;)
    {
        compteur++;

        PRINTF("Task_Message : compteur = %u \r\n",
               (unsigned int)compteur);

        /* Message périodique toutes les 2 secondes environ. */
        vTaskDelay(pdMS_TO_TICKS(2000U));
    }
}

int main(void)
{
    BOARD_InitPins();
    BOARD_BootClockRUN();
    BOARD_InitDebugConsole();

    /*
     * Préparation de la broche de la LED rouge.
     * Nous réutilisons les macros de la FRDM -KL28Z utilisées au TD1 et
expliquées au chapitre 4.
     */
    CLOCK_EnableClock(kCLOCK_PortE);
    PORT_SetPinMux(BOARD_LED_RED_GPIO_PORT,
                   BOARD_LED_RED_GPIO_PIN,
                   kPORT_MuxAsGpio);
    LED_RED_INIT(LOGIC_LED_OFF);

    PRINTF(" \r\nINF1633  -TD5 FreeRTOS \r\n");
    PRINTF("Creation des deux taches... \r\n");

    if (xTaskCreate(Task_LED,
                    "LED",
                    256U,
                    NULL,
                    1U,
                    NULL) != pdPASS)
    {
        PRINTF("ERREUR : creation de Task_LED impossible. \r\n");
        for (;;)
        {
        }
    }

    if (xTaskCreate(Task_Message,
                    "Message",
                    256U,
                    NULL,
                    1U,
                    NULL) != pdPASS)
    {
        PRINTF("ERREUR : creation de Task_Message impossible. \r\n");
        for (;;)
        {
        }
    }

    PRINTF("Demarrage de l'ordonnanceur. \r\n\r\n");

    vTaskStartScheduler();

    /* Normalement jamais atteint. */
    PRINTF("ERREUR : retour de vTaskStartScheduler(). \r\n");

    for (;;)
    {
    }
}
