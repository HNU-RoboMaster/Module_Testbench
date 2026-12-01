/**
 ******************************************************************************
 * @file    time_base.c
 * @brief   全局毫秒级系统时基,由 TIM4 更新中断维护
 ******************************************************************************
 */

#include "time_base.h"
#include "tim.h"

/* 全局系统时基,由 TIM4 更新中断每 1ms 自增一次 */
volatile uint32_t time_base_tick = 0;

/**
 * @brief 启动 1ms 系统时基
 * @note  TIM4 由 CubeMX 生成配置(MX_TIM4_Init):计数时钟 240MHz/240 = 1MHz,
 *        自动重装值 1000,即每 1ms 产生一次更新中断
 */
void time_base_init(void)
{
    if (HAL_TIM_Base_Start_IT(&htim4) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
 * @brief HAL 定时器更新中断回调
 * @note  该弱函数在此统一实现,若其他定时器也需要更新回调,请在此内部分派
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM4)
    {
        time_base_tick++;
    }
}
