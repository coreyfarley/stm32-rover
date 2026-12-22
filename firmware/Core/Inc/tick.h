/**
  ******************************************************************************
  * @file    tick.h
  * @brief   1ms SysTick time base and periodic task helper
  ******************************************************************************
  */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef TICK_H
#define TICK_H

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include <stdint.h>

/* Exported functions prototypes ---------------------------------------------*/
bool tick_due(uint32_t *plast_ms, uint32_t period_ms);

#endif /* TICK_H */