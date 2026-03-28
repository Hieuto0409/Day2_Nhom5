/*
 * bai_2.c
 *
 *  Created on: Mar 28, 2026
 *      Author: MSI PC
 */

#include <stdio.h>
#include <stdint.h>
#include <stm32f401re_gpio.h>
#include <stm32f401re_rcc.h>


#define GPIO_PIN_SET                1
#define GPIO_PIN_RESET              0
#define GPIO_PIN_LOW                0
#define GPIO_PIN_HIGH               1

#define BUZZER_GPIO_PORT            GPIOC
#define BUZZER_GPIO_PIN             GPIO_Pin_9
#define BUZZER_PIN9                 9
#define BUZZERControl_SetClock      RCC_AHB1Periph_GPIOC

#define BUTTON_GPIO_PORT            GPIOB
#define BUTTON_GPIO_PIN             GPIO_Pin_4
#define BUTTON_B5_PIN               4
#define BUTTONControl_SetClock      RCC_AHB1Periph_GPIOB

static void Buzzer_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_AHB1PeriphClockCmd(BUZZERControl_SetClock, ENABLE);
    GPIO_InitStructure.GPIO_Pin = BUZZER_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN ;

    GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStructure);
}

static void Button_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_AHB1PeriphClockCmd(BUTTONControl_SetClock , ENABLE);
	GPIO_InitStructure.GPIO_Pin = BUTTON_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

	GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure);
}
static void BuzzerControl_SetStatus(GPIO_TypeDef * GPIOx, uint8_t GPIO_PIN, uint8_t Status)
{
    if (Status == GPIO_PIN_SET)
    {
        GPIOx->BSRRL |= 1 << GPIO_PIN;
    }

    if (Status == GPIO_PIN_RESET)
    {
    	GPIOx->BSRRH |= 1 << GPIO_PIN;
    }
}

static uint8_t Button_GetLogic(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	return GPIO_ReadInputDataBit(GPIOx, GPIO_Pin);
}

void Delay_ms(uint32_t ms){
	for(uint32_t i = 0; i < ms ; i++)
	{
		for(uint32_t j = 0;j < 5000; j++);
	}
}

int main(void)
{
	SystemCoreClockUpdate();
	Button_Init();
	Buzzer_Init();

    /* Loop forever */
	    while(1)
	    {
	        if (Button_GetLogic(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == 0)
	        {
	            BuzzerControl_SetStatus(BUZZER_GPIO_PORT, BUZZER_PIN9, GPIO_PIN_SET);
	        }
	        else
	        {
	            BuzzerControl_SetStatus(BUZZER_GPIO_PORT, BUZZER_PIN9, GPIO_PIN_RESET);
	        }
	    }
}
