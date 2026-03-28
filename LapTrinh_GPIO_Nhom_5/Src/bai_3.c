/*
 * bai_3.c
 *
 *  Created on: Mar 28, 2026
 *      Author: MSI PC
 */

#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"

//Define Logic GPIO_PIN--------------------------------------------------------
#define GPIO_PIN_SET 						1
#define GPIO_PIN_RESET 						0
#define GPIO_PIN_LOW 						0
#define GPIO_PIN_HIGH 						1

//Define GPIO_PIN--------------------------------------------------------------
#define LEDRED_GPIO_PORT					GPIOB
#define LEDRED_GPIO_PIN                     GPIO_Pin_13
#define LEDRED_PIN                 			13
#define LEDREDControl_SetClock				RCC_AHB1Periph_GPIOB
#define BUTTON_GPIO_PORT					GPIOB
#define BUTTON_GPIO_PIN 					GPIO_Pin_3
#define BUTTON_B2_PIN					    3
#define BUTTONControl_SetClock				RCC_AHB1Periph_GPIOB

static
void LedControl_SetStatus(GPIO_TypeDef * GPIOx, uint8_t GPIO_PIN, uint8_t Status)
{

	//Set bit
	if (Status == GPIO_PIN_SET)
	{
		GPIOx->BSRRL |= 1 << GPIO_PIN;
	}
	//Reset bit
	if (Status == GPIO_PIN_RESET)
	{
		GPIOx->BSRRH |= 1 << GPIO_PIN;
	}
}

static
uint8_t ButtonRead_Status(GPIO_TypeDef * GPIOx, uint32_t GPIO_PIN)
{
	uint32_t Read_Pin;

	Read_Pin = (GPIOx->IDR) >> GPIO_PIN;
	Read_Pin = Read_Pin & 0x01;

	return Read_Pin;
}
//Delay
static void Delay(uint32_t ms)
{
	uint32_t i,j;
	for (i = 0 ; i < ms ; i ++)
	{
		for (j = 0; j<5000; j++){;}
	}
}

static
void Led_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(LEDREDControl_SetClock, ENABLE);
	GPIO_InitStructure.GPIO_Pin = LEDRED_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_Init(LEDRED_GPIO_PORT, &GPIO_InitStructure);
}


static
void Button_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure ;
	RCC_AHB1PeriphClockCmd(BUTTONControl_SetClock, ENABLE);
	GPIO_InitStructure.GPIO_Pin = BUTTON_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP ;
	GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure);
}
static
void AppInitCommon(void)
{
	SystemCoreClockUpdate();
	Button_Init();
	Led_Init();
}

int main(void)
{

	AppInitCommon();

	while(1)
	{
		//on
		if (ButtonRead_Status (BUTTON_GPIO_PORT, BUTTON_B2_PIN) == GPIO_PIN_LOW)
		{
			Delay(5);
			LedControl_SetStatus (LEDRED_GPIO_PORT, LEDRED_PIN, GPIO_PIN_SET);
		}

		//off
		else
		{
			LedControl_SetStatus (LEDRED_GPIO_PORT, LEDRED_PIN, GPIO_PIN_RESET);
		}
	}
}
