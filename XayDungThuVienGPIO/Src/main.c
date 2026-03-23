#include "stm32f401re_gpio.h"

/* ===== DEFINE ===== */
#define LED_PORT    GPIOA
#define LED_PIN     GPIO_Pin_0

#define BUZZER_PORT GPIOC
#define BUZZER_PIN  GPIO_Pin_9

#define BUTTON_PORT GPIOB
#define BUTTON_PIN  GPIO_Pin_3

int main(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    /* ===== LED ===== */
    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = LED_PIN;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_DOWN;
    GPIO_Init(LED_PORT, &GPIO_InitStruct);

    /* ===== BUZZER ===== */
    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = BUZZER_PIN;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_Init(BUZZER_PORT, &GPIO_InitStruct);

    /* ===== BUTTON ===== */
    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin  = BUTTON_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(BUTTON_PORT, &GPIO_InitStruct);

    /* ===== LOOP ===== */
    while (1)
    {
        if (GPIO_ReadInputDataBit(BUTTON_PORT, BUTTON_PIN) == Bit_RESET)
        {
            GPIO_SetBits(LED_PORT, LED_PIN);
            GPIO_SetBits(BUZZER_PORT, BUZZER_PIN);
        }
        else
        {
            GPIO_ResetBits(LED_PORT, LED_PIN);
            GPIO_ResetBits(BUZZER_PORT, BUZZER_PIN);
        }
    }
}
