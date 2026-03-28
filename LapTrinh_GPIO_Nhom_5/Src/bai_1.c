/*
 * bai_1.c
 *
 *  Created on: Mar 28, 2026
 *      Author: MSI PC
 */

#include <stdint.h>
#include <stm32f401re_gpio.h>
#include <stm32f401re_rcc.h>

#define LOW                 0
#define BTN_PRESS           LOW

#define GPIO_PIN_SET        1
#define GPIO_PIN_RESET      0

#define LED_GPIO_PORT       GPIOA
#define LED_GPIO_PIN        GPIO_Pin_5
#define LEDControl_SetClock RCC_AHB1Periph_GPIOA

#define BUTTON_GPIO_PORT       GPIOC
#define BUTTON_GPIO_PIN        GPIO_Pin_13
#define BUTTONControl_SetClock RCC_AHB1Periph_GPIOC


void delay(void)
{
    for(uint32_t i = 0; i < 500000; i++);
}


static void Led_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(LEDControl_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);
}


static void Button_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(BUTTONControl_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Pin = BUTTON_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure);
}


static void LedControl_SetStatus(GPIO_TypeDef *GPIOx, uint16_t GPIO_PIN, uint8_t Status)
{
    if(Status == GPIO_PIN_SET)
    {
        GPIOx->BSRRL = GPIO_PIN;
    }
    else
    {
        GPIOx->BSRRH = GPIO_PIN;
    }
}

static uint8_t ButtonRead_Status(GPIO_TypeDef *GPIOx, uint16_t GPIO_PIN)
{
    uint8_t Read_Pin;

    Read_Pin = (GPIOx->IDR & GPIO_PIN) ? 1 : 0;

    return Read_Pin;
}


int main(void)
{
    uint8_t led_status = 0;
    uint8_t button_state;
    uint8_t last_button_state = 1;

    Led_init();
    Button_init();

    while(1)
    {
        button_state = ButtonRead_Status(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN);

        if(button_state == BTN_PRESS && last_button_state == 1)
        {
            delay();

            led_status = !led_status;

            LedControl_SetStatus(LED_GPIO_PORT, LED_GPIO_PIN, led_status);
        }

        last_button_state = button_state;
    }
}
