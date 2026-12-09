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
#include "fsl_clock.h"
#include "fsl_lpi2c.h"
#include "fsl_common.h"
#include "bmp280.h"


#define TD3_I2C_BASE        LPI2C1
#define TD3_I2C_BAUDRATE_HZ (100000U)

/* TD4 : contrôleur UART du MKL28Z + interface XBee */
#include "xbee_uart.h"


/* TD5 : noyau FreeRTOS et gestion des tâches */
#include "fsl_gpio.h"
#include "fsl_port.h"

#include "FreeRTOS.h"
#include "task.h"

/* ================================================================
 * PROTOTYPES
 * ================================================================ */
/* TD5 : prototypes des deux tâches */
static void Task_Mesure(void *pvParameters);
static void Task_LED(void *pvParameters);

/* TD5 : Le corps de la tâche de mesure. */
static void Task_Mesure(void *pvParameters)
{
	/* TD2 : déclarer la variable/structure nécessaire pour recevoir l'heure. */
	rtc_datetime_t date = {0};

	/* TD3 : déclarer la variable utilisée pour recevoir la température. */
	int32_t centiC = 0;
	int32_t magnitude;
	status_t status;


	/* Prévoir un espace pour construire le message à afficher/transmettre. */
	char message[64];

	(void)pvParameters;

	while (1)
	{
		/* TD3/BMP280 : lancer la conversion forcee, attendre sa fin et lire la temperature
		compensee. */
		status = BMP280_ReadTemperatureCentiC(TD3_I2C_BASE, &centiC);

		if (status != kStatus_Success)
		{
		    PRINTF("Erreur lecture BMP280, status=%ld\r\n", (long)status);
		    vTaskDelay(pdMS_TO_TICKS(5000U));
		    continue;
		}

		magnitude = (centiC < 0) ? -centiC : centiC;


		/* TD2 : lire l'heure courante dans la RTC. */
		RTC_GetDatetime(RTC, &date);


		/* TD2 + TD3 + chapitre 12 : construire le message HH:MM:SS + température avec un formatage
		borné et vérifier le résultat. */
		int longueur = snprintf(message, sizeof message,
						"[%02u:%02u:%02u] Temperature : %s%d.%d deg C\r\n",
						(unsigned int)date.hour,
						(unsigned int)date.minute,
						(unsigned int)date.second,
						(centiC < 0) ? "-" : "",
						(int)(magnitude / 100),
						(int)((magnitude / 10) % 10));

		/* TD1/TD2 : afficher le message sur la console OpenSDA. */
		if (longueur < 0 || (size_t)longueur >= sizeof message)
		{
			PRINTF("Erreur de formatage ou message tronque\r\n");
		}
		else
		{
			PRINTF("%s", message);

		/* TD4 : transmettre exactement le même message au XBee. */
			XBEE_UART_SendString(message);

		}




		/* TD5 : attendre ~5 s en convertissant les millisecondes en ticks. */
		vTaskDelay(pdMS_TO_TICKS(5000U));
	}
}

/* TD5 : tâche indépendante de clignotement. */
static void Task_LED(void *pvParameters)
{
    (void)pvParameters;

    while (1)
    {
    	/* TD5 : changer l'état de la LED rouge de la FRDM-KL28Z. */
        LED_RED_TOGGLE();

        /* TD5 : attendre ~500 ms (convertir en ticks) sans monopoliser le CPU. */
        vTaskDelay(pdMS_TO_TICKS(500U));
    }
}



static void TD3_InitI2C(void)
{
    lpi2c_master_config_t masterConfig;
    uint32_t sourceClockHz;
    CLOCK_EnableClock(kCLOCK_PortC);
    PORT_SetPinMux(PORTC, 1U, kPORT_MuxAlt2); /* PTC1 -> SCL */
    PORT_SetPinMux(PORTC, 2U, kPORT_MuxAlt2); /* PTC2 -> SDA */

    /* Signature et choix horloge a confirmer avec SDK KL28 du laboratoire. */
    CLOCK_SetIpSrcDiv(kCLOCK_Lpi2c1, kCLOCK_IpSrcFircAsync, 0U, 0U);
    sourceClockHz = CLOCK_GetIpFreq(kCLOCK_Lpi2c1);

    LPI2C_MasterGetDefaultConfig(&masterConfig);
    masterConfig.baudRate_Hz = TD3_I2C_BAUDRATE_HZ;
    LPI2C_MasterInit(TD3_I2C_BASE, &masterConfig, sourceClockHz);
}



int main(void)
{
		/* TD1 : initialisation générale de la FRDM-KL28Z et de la console avec les wrappers du projet
		qualifié (BOARD_InitPins(), BOARD_BootClockRUN(), BOARD_InitDebugConsole()). */
	    BOARD_InitPins();
	    BOARD_BootClockRUN();
	    BOARD_InitDebugConsole();

	    PRINTF(" \r\n=============================================== \r\n");
		PRINTF(" INF1633 - Projet : Station environnementale \r\n");
		PRINTF("===================================================== \r\n\r\n");


	    /* TD2 : initialiser et régler la RTC. */

		rtc_datetime_t date = {0};
		rtc_config_t rtcConfig;
		status_t status;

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
	    PRINTF("RTC initialisee............OK \r\n");


	    /* TD3 : initialiser I2C puis verifier l’ID 0x58 et les coefficients du BMP280. */
		TD3_InitI2C();

		status = BMP280_Init(TD3_I2C_BASE);
		if (status != kStatus_Success)
		{
			PRINTF("Echec identification BMP280, status=%d\r\n", (int)status);
			PRINTF("Verifier 3.3V, GND, SDA, SCL, CSB, SDO et adresse. \r\n");
		}
		else
		{
		    PRINTF("BMP280 detecte.........OK\r\n");
		}


		/* TD4 : initialiser la liaison UART utilisée par le XBee. */
		if (XBEE_UART_Init() != kStatus_Success)
		    {
		        PRINTF("ERREUR : UART2 n'a pas pu etre initialise. \r\n");
		        while (1)
		        {
		        }
		    }
		PRINTF("UART/XBee local.........OK\r\n");



		/* TD5 : initialiser la LED rouge. */
		CLOCK_EnableClock(kCLOCK_PortE);
		PORT_SetPinMux(BOARD_LED_RED_GPIO_PORT,
					   BOARD_LED_RED_GPIO_PIN,
					   kPORT_MuxAsGpio);
		LED_RED_INIT(LOGIC_LED_OFF);

		/* TD5 : créer Task_Mesure avec tous les paramètres requis. */
		if (xTaskCreate(Task_Mesure,
								"Task_Mesure",
								256U,
								NULL,
								1U,
								NULL) != pdPASS)
				{
					PRINTF("ERREUR : creation de Task_Mesure impossible. \r\n");
					for (;;)
					{
					}
				}


		/* TD5 : créer Task_LED avec tous les paramètres requis. */
		if (xTaskCreate(Task_LED,
						"Task_LED",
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


		/* TD5 : démarrer l'ordonnanceur. */
		PRINTF("Demarrage FreeRTOS.........OK\r\n");
		vTaskStartScheduler();

		/* Cette partie ne devrait normalement pas être atteinte. */
		PRINTF("ERREUR : retour de vTaskStartScheduler(). \r\n");
		for (;;)
		{
		}

}


