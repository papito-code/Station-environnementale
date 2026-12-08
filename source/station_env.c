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
#include "td3_delay.h"

#define TD3_I2C_BASE        LPI2C1
#define TD3_I2C_BAUDRATE_HZ (100000U)

/* TD4 : contrôleur UART du MKL28Z + interface XBee */
#include "xbee_uart.h"

/* 1 = carte émettrice ; 0 = carte réceptrice */
#define MODE_EMETTEUR  1

/* TD5 : noyau FreeRTOS et gestion des tâches */
#include "fsl_gpio.h"
#include "fsl_port.h"

#include "FreeRTOS.h"
#include "task.h"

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
		//Variables RTC
	    rtc_datetime_t date = {0};
	    rtc_config_t rtcConfig;
	    status_t status;

	    //Variables bmp280
	    int32_t centiC = 0;
		int32_t magnitude;

		//Variables xBee
		uint8_t caractere;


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


#if 0 //A adpater au projet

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






	    PRINTF("LPI2C1 -100 kHz\r\n");
		TD3_InitI2C();

		status = BMP280_Init(TD3_I2C_BASE);
		if (status != kStatus_Success)
		{
			//PRINTF("Echec identification BMP280, status=%ld \r\n", (long)status);

			PRINTF("Echec identification BMP280, status=%d\r\n", (int)status);
			PRINTF("Verifier 3.3V, GND, SDA, SCL, CSB, SDO et adresse. \r\n");
			//while (1) { } // a adapter au projet
		}
		PRINTF("BMP280 identifie (Chip ID 0x58). \r\n");



#if 0 // a modifier pour adapter au projet
		while (1)
		{
			status = BMP280_ReadTemperatureCentiC(TD3_I2C_BASE, &centiC);
			if (status == kStatus_Success)
			{
				magnitude = (centiC < 0) ? -centiC : centiC;
				PRINTF("Temperature : %s%d.%c%c deg C\r\n",
					   (centiC < 0) ? "-" : "",
					   (int)(magnitude / 100),
					   (int)('0' + (magnitude / 10) % 10),
					   (int)('0' + magnitude % 10));
			}
			else
			{
				PRINTF("Erreur lecture BMP280, status=%ld \r\n", (long)status);
			}
			TD3_DelayMs(2000U);
		}

#endif


#if 0//a modifier pour adapter au projet 				xbee
		if (XBEE_UART_Init() != kStatus_Success)
		    {
		        PRINTF("ERREUR : UART2 n'a pas pu etre initialise. \r\n");
		        while (1)
		        {
		        }
		    }

#if MODE_EMETTEUR

		PRINTF("Mode EMETTEUR. \r\n");

		while (1)
		{
			PRINTF("Appuyez sur une touche pour envoyer un message. \r\n");
			GETCHAR();

			XBEE_UART_SendString("Bonjour depuis la FRDM -KL28Z ! \r\n");
			PRINTF("Message remis a UART2/XBee local. Verifiez XCTUdistant. \r\n\r\n");
		}

#else

		PRINTF("Mode RECEPTEUR. \r\n");
		PRINTF("Attente de caracteres provenant du XBee... \r\n\r\n");

		while (1)
		{
			if (XBEE_UART_ReadByte(&caractere) == kStatus_Success)
			{
				/* Chaque octet reçu par UART2 est recopié sur la console
	OpenSDA. */
				PRINTF("%c", caractere);
			}
		}

#endif
#endif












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


