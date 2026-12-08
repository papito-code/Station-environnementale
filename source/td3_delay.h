/*
 * td3_delay.h
 *
 *  Created on: Dec. 7, 2026
 *      Author: Abdramane
 */
#ifndef TD3_DELAY_H_
#define TD3_DELAY_H_

#include "fsl_common.h"
#include "fsl_clock.h"

/* Temporisation bloquante qui utilise SysTick sans interruption. */
static inline void TD3_DelayMs(uint32_t milliseconds)
{
    uint32_t ticksPerMs = (CLOCK_GetCoreSysClkFreq() + 999U) / 1000U;

    SysTick->LOAD = ticksPerMs - 1U;
    SysTick->VAL = 0U;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    while (milliseconds > 0U)
    {
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0U)
        {
        }
        --milliseconds;
    }

    SysTick->CTRL = 0U;
}

#endif

