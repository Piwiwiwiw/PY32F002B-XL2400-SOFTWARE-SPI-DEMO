#include "RF_Delay.h"
extern TIM_HandleTypeDef htim_delay;
//微秒延时函数
void DelayUs(uint16_t us)
{

    __HAL_TIM_SET_AUTORELOAD(&htim_delay, us);
    
    // 清零计数器
    __HAL_TIM_SET_COUNTER(&htim_delay, 0);
    
    // 清除所有标志
    __HAL_TIM_CLEAR_FLAG(&htim_delay, TIM_FLAG_UPDATE);
    
    // 启动定时器
    HAL_TIM_Base_Start(&htim_delay);
    
    // 等待更新事件（溢出）标志
    while (!__HAL_TIM_GET_FLAG(&htim_delay, TIM_FLAG_UPDATE))
    {
        // 空循环等待标志置位
    }
		HAL_TIM_Base_Stop(&htim_delay);
    // 清除标志
    __HAL_TIM_CLEAR_FLAG(&htim_delay, TIM_FLAG_UPDATE);
		__HAL_TIM_SET_COUNTER(&htim_delay, 0);
} 

//毫秒延时函数
void DelayMs(unsigned char Time)
{
	DelayUs(1000*Time);
}


