#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"
#include "misc.h"
#include "stm32f401re_exti.h"
#include "stm32f401re_syscfg.h"
#include <stdint.h>

#define GPIO_PIN_SET       1
#define GPIO_PIN_RESET     0

#define LEDGREEN_GPIO_PORT       GPIOA
#define LEDGREEN_GPIO_PIN        GPIO_Pin_0
#define LEDGREEN_PIN             0
#define LEDGREEN_SetClock        RCC_AHB1Periph_GPIOA

#define BUTTONB2_IT_GPIO_PORT    GPIOB
#define BUTTONB2_IT_GPIO_PIN     GPIO_Pin_3
#define BUTTONB2_PIN             3
#define BUTTONIT_SetClock        RCC_AHB1Periph_GPIOB

volatile uint8_t Status = 0;

static void Delay(volatile uint32_t time)
{
    while(time--);
}

static void Led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(LEDGREEN_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = LEDGREEN_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;

    GPIO_Init(LEDGREEN_GPIO_PORT, &GPIO_InitStructure);
}

static void Interrupt_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // PB3 input
    RCC_AHB1PeriphClockCmd(BUTTONIT_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Pin   = BUTTONB2_IT_GPIO_PIN;
    GPIO_Init(BUTTONB2_IT_GPIO_PORT, &GPIO_InitStructure);

    // Nối EXTI3 với PB3
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOB, EXTI_PinSource3);

    // Cấu hình EXTI line 3
    EXTI_InitStructure.EXTI_Line    = EXTI_Line3;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    // Cấu hình NVIC
    NVIC_InitStructure.NVIC_IRQChannel = EXTI3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

static void LedControl_SetStatus(GPIO_TypeDef *GPIOx, uint8_t GPIO_PIN, uint8_t StatusLed)
{
    if (StatusLed == GPIO_PIN_SET)
    {
        GPIOx->BSRRL = (1 << GPIO_PIN);
    }
    else
    {
        GPIOx->BSRRH = (1 << GPIO_PIN);
    }
}

void EXTI3_IRQHandler(void)
{
    Status = 1;
    EXTI_ClearITPendingBit(EXTI_Line3);
}

int main(void)
{
    SystemCoreClockUpdate();
    Led_Init();
    Interrupt_Init();

    while (1)
    {
        if (Status == 1)
        {
            LedControl_SetStatus(LEDGREEN_GPIO_PORT, LEDGREEN_PIN, GPIO_PIN_SET);
            Delay(500000);
            LedControl_SetStatus(LEDGREEN_GPIO_PORT, LEDGREEN_PIN, GPIO_PIN_RESET);
                        Status = 0;
                    }
                }
            }
