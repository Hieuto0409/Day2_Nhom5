/*
 * bai_2.c
 *
 *  Created on: Mar 28, 2026
 *      Author: MSI PC
 */


#include "NVIC.h"
#include <stm32f401re_RCC.h>
#include <stm32f401re_GPIO.h>
#include <stm32f401re_EXTI.h>
#include <stm32f401re_SYSCFG.h>

// Định nghĩa macro cho LED GREEN (PA0)[cite: 4]
#define LEDGREEN_SetClock      RCC_AHB1Periph_GPIOA
#define LEDGREEN_GPIO_PORT     GPIOA
#define LEDGREEN_GPIO_PIN      GPIO_Pin_0

// Định nghĩa macro cho Nút nhấn B2 (PB3)[cite: 4]
#define BUTTONIT_SetClock      RCC_AHB1Periph_GPIOB
#define BUTTONB2_IT_GPIO_PORT  GPIOB
#define BUTTONB2_IT_GPIO_PIN   GPIO_Pin_3

// Biến toàn cục để nhận biết trạng thái ngắt
volatile uint8_t Status = 0;
volatile uint8_t LedState = 0;

// Khai báo hàm nguyên mẫu
static void Led_Init(void);
static void Interruppt_Init(void);
static void LedControl_SetStatus(uint8_t status);
static void Delay(uint32_t count);

int main(void)
{
    // Cập nhật System Core Clock[cite: 4]
    SystemCoreClockUpdate();

    // Khởi tạo các ngoại vi[cite: 4]
    Led_Init();
    Interruppt_Init();

    while(1)
    {
        // Kiểm tra biến Status và gọi hàm điều khiển[cite: 4]
        if (Status == 1)
        {
            // Đảo trạng thái hiển thị
            LedState = !LedState;
            LedControl_SetStatus(LedState);
            Delay(500);

            Status = 0;
        }
    }
}

// Cấu hình LED PA0 ở chế độ Output[cite: 4]
static void Led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(LEDGREEN_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Pin = LEDGREEN_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;

    GPIO_Init(LEDGREEN_GPIO_PORT, &GPIO_InitStructure);
}

// Cấu hình ngắt ngoài nút B2 PB3[cite: 4]
static void Interruppt_Init(void)
{
    // Bước 4.1: Khai báo biến cấu trúc[cite: 4]
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // Bước 4.2: Cấu hình GPIO Input cho nút PB3[cite: 4]
    RCC_AHB1PeriphClockCmd(BUTTONIT_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Pin = BUTTONB2_IT_GPIO_PIN;
    GPIO_Init(BUTTONB2_IT_GPIO_PORT, &GPIO_InitStructure);

    // Bước 4.3: Cấu hình kết nối Line 3[cite: 4]
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOB, EXTI_PinSource3);

    // Bước 4.4 (EXTI): Cấu hình ngắt sườn xuống[cite: 4]
    EXTI_InitStructure.EXTI_Line = EXTI_Line3;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    // Bước 4.4 (NVIC): Cấu hình trình phục vụ ngắt[cite: 4]
    NVIC_InitStructure.NVIC_IRQChannel = EXTI3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

// Hàm phục vụ ngắt cho EXTI Line 3[cite: 4]
void EXTI3_IRQHandler(void)
{
    // Cập nhật giá trị Status khi có ngắt[cite: 4]
    Status = 1;

    // Xóa cờ ngắt[cite: 4]
    EXTI_ClearITPendingBit(EXTI_Line3);
}

// Hàm điều khiển trạng thái LED[cite: 4]
static void LedControl_SetStatus(uint8_t status)
{
    if(status)
    {
        GPIO_SetBits(LEDGREEN_GPIO_PORT, LEDGREEN_GPIO_PIN);
    }
    else
    {
        GPIO_ResetBits(LEDGREEN_GPIO_PORT, LEDGREEN_GPIO_PIN);
    }
}

// Hàm delay cơ bản
static void Delay(uint32_t count)
{
    while(count--);
}
