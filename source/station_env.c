/* ================================================================
* FICHIERS D'EN-TETE -
* ================================================================ */
/* TD1 : initialisation de la carte et console OpenSDA */
#include <stdio.h>
#include <stdint.h>

#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"

/* TD2 : périphérique RTC du MKL28Z */
#include "fsl_rtc.h"

/* TD3 : contrôleur I2C du MKL28Z + module BMP280 */


/* TD4 : contrôleur UART du MKL28Z + interface XBee */


/* TD5 : noyau FreeRTOS et gestion des tâches */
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

	    rtc_datetime_t date = {0};
	    rtc_config_t rtcConfig;
	    status_t status;

	    /*  ---------------------------------------------------------
	     * Initialisation de la carte et de la console
	     * ---------------------------------------------------------*/
	    BOARD_InitPins();
	    BOARD_BootClockRUN();
	    BOARD_InitDebugConsole();

	    PRINTF(" \r\n=============================================== \r\n");
	    PRINTF(" INF1633 - Projejt : Station environnementale \r\n");
	    PRINTF("===================================================== \r\n\r\n");

	    /*  ---------------------------------------------------------
	     * Configuration du périphérique RTC
	     * ---------------------------------------------------------*/

	    RTC_GetDefaultConfig(&rtcConfig);
	    RTC_Init(RTC, &rtcConfig);
	    RTC_SetClockSource(RTC);

	    /*  ---------------------------------------------------------
	     * Définition de la date et de l'heure initiales
	     * ---------------------------------------------------------*/
	    date.year   = 2026U;
	    date.month  = 1U;
	    date.day    = 1U;
	    date.hour   = 0U;
	    date.minute = 0U;
	    date.second = 0U;

	    /*  ---------------------------------------------------------
	     * Chargement de la date/heure dans la RTC
	     * ---------------------------------------------------------*/

	    /* Le compteur doit être arrêté avant de modifier l'heure. */
	    RTC_StopTimer(RTC);

	    status = RTC_SetDatetime(RTC, &date);

	    if (status != kStatus_Success)
	    {
	        PRINTF("Erreur : date ou heure invalide. \r\n");

	        /* On arrête ici le programme pour rendre l'erreur visible. */
	        while (1)
	        {
	        }
	    }

	    /* À partir d'ici, le périphérique commence à compter le temps. */
	    RTC_StartTimer(RTC);

	    //ligne 122 a 159 A adpater au projet
#if 0

	    PRINTF("RTC initialisee a 00:00:00. \r\n\r\n");



	    /*  ---------------------------------------------------------
	     * 5. Boucle principale
	     * ---------------------------------------------------------*/



	    while (1)
	    {
	        PRINTF("Appuyez sur une touche pour afficher l'heure : ");

	        /*
	         * GETCHAR() attend la réception d'un caractère sur la
	         * console série. Pendant cette attente, le programme ne
	         * calcule pas lui -même les secondes de la RTC.
	         */
	        (void)GETCHAR();

	        /*
	         * Lit la date/heure actuellement maintenue par le matériel
	         * et écrit les valeurs dans la structure date.
	         */
	        RTC_GetDatetime(RTC, &date);

	        /* Affichage au format HH:MM:SS avec deux chiffres par champ. */
	        PRINTF(" \r\nHeure actuelle : %02u:%02u:%02u \r\n\r\n",
	               (unsigned int) date.hour,
	               (unsigned int)date.minute,
	               (unsigned int)date.second);
	    }

#endif


#if 0 //ancien code td5, a adapter au projet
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

#endif
