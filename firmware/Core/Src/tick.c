/**
  ******************************************************************************
  * @file    tick.c
  * @brief   SysTick setup (overrides HAL_InitTick) and tick_due()
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tick.h"

/* Functions -----------------------------------------------------------------*/
/* HAL calls this at boot and after clock changes */
HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
{
    /* Clocks per 1 ms (minus 1 because count includes 0)*/
    const uint32_t reload = (SystemCoreClock / 1000U) - 1U;

    /* LOAD register is only 24 bits*/
    if (reload > SysTick_LOAD_RELOAD_Msk)
    {
        return HAL_ERROR;
    }

    /* 4 priority bits on this chip - valid values are 0-15 */
    if (TickPriority > 15U)
    {
        return HAL_ERROR;
    }

    SysTick->CTRL = 0U;         /* stop while reconfiguring */
    SysTick->LOAD = reload;
    SysTick->VAL  = 0U;         /* start a fresh 1 ms period */

    NVIC_SetPriority(SysTick_IRQn, TickPriority);
    uwTickPrio = TickPriority;   // HAL reuses this after clock changes

    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk      /* processor clock */
                  | SysTick_CTRL_TICKINT_Msk        /* interrupt on 0 */
                  | SysTick_CTRL_ENABLE_Msk;        /* start counting */

    return HAL_OK;
}

bool tick_due(uint32_t *plast_ms, uint32_t period_ms)
{
    const uint32_t now = HAL_GetTick();

    if ((now - *plast_ms) >= period_ms)
    {
        *plast_ms = now;
        return true;
    }

    return false;
}