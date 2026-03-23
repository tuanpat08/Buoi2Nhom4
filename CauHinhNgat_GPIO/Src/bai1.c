#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"
#include "misc.h"
#include "stm32f401re_exti.h"
#include "stm32f401re_syscfg.h"
#include <stdint.h>

#define GPIO_PIN_SET       1
#define GPIO_PIN_RESET     0

#define LED_GPIO_PORT              GPIOA
#define LED_GPIO_PIN               GPIO_Pin_5
#define LEDControl_SetClock        RCC_AHB1Periph_GPIOA

#define BUTTON_IT_GPIO_PORT        GPIOC
#define BUTTON_IT_GPIO_PIN         GPIO_Pin_13
#define BUTTONIT_SetClock          RCC_AHB1Periph_GPIOC

volatile uint8_t Status = 0;

static void Delay(volatile uint32_t time)
{
    while(time--);
}

static void Led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(LEDControl_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;

    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);
}

static void Interrupt_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // PC13 input
    RCC_AHB1PeriphClockCmd(BUTTONIT_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Pin   = BUTTON_IT_GPIO_PIN;
    GPIO_Init(BUTTON_IT_GPIO_PORT, &GPIO_InitStructure);

    // Nối EXTI13 với PC13
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOC, EXTI_PinSource13);

    // Cấu hình EXTI line 13
    EXTI_InitStructure.EXTI_Line    = EXTI_Line13;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    // Cấu hình NVIC
    NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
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

void EXTI15_10_IRQHandler(void)
{
    if (EXTI_GetFlagStatus(EXTI_Line13) == SET)
    {
        Status = 1;
        EXTI_ClearITPendingBit(EXTI_Line13);
    }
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
            LedControl_SetStatus(LED_GPIO_PORT, 5, GPIO_PIN_SET);
            Delay(2000000);
            LedControl_SetStatus(LED_GPIO_PORT, 5, GPIO_PIN_RESET);
            Status = 0;
                    }
                }
            }
