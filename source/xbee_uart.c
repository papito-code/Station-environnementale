#include <string.h>
#include <stdint.h>
#include "fsl_clock.h"
#include "fsl_port.h"
#include "fsl_lpuart.h"
#include "xbee_uart.h"

/* LPUART2 du MKL28Z : D11/PTD2 = RX ; D12/PTD3 = TX. */
status_t XBEE_UART_Init(void)
{
    lpuart_config_t config;

    CLOCK_EnableClock(kCLOCK_PortD);
    PORT_SetPinMux(PORTD, 2U, kPORT_MuxAlt3);
    PORT_SetPinMux(PORTD, 3U, kPORT_MuxAlt3);

    LPUART_GetDefaultConfig(&config);
    config.baudRate_Bps = 115200U;
    config.parityMode = kLPUART_ParityDisabled;
    config.stopBitCount = kLPUART_OneStopBit;
    config.enableTx = true;
    config.enableRx = true;

    CLOCK_SetIpSrcDiv(kCLOCK_Lpuart2, kCLOCK_IpSrcFircAsync, 0U, 0U);
    return LPUART_Init(LPUART2, &config, CLOCK_GetIpFreq(kCLOCK_Lpuart2));
}

/* Envoi bloquant d'une chaîne (sans son terminateur NUL). */
void XBEE_UART_SendString(const char *text)
{
    if (text == NULL)
    {
        return;
    }

    LPUART_WriteBlocking(LPUART2, (const uint8_t *)text, strlen(text));
}

/* Réception bloquante d'un octet ; statut transmis à l'appelant. */
status_t XBEE_UART_ReadByte(uint8_t *data)
{
    if (data == NULL)
    {
        return kStatus_InvalidArgument;
    }

    return LPUART_ReadBlocking(LPUART2, data, 1U);
}
