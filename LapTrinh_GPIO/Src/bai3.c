#include "stm32f401re_gpio.h"
#include "stm32f401re_rcc.h"
#include <stdint.h>

#define GPIO_PIN_SET       1
#define GPIO_PIN_RESET     0
#define GPIO_PIN_LOW       0
#define GPIO_PIN_HIGH      1

#define LEDRED_GPIO_PORT              GPIOB
#define LEDRED_GPIO_PIN               GPIO_Pin_13
#define LEDRED_PIN                    13
#define LEDREDControl_SetClock        RCC_AHB1Periph_GPIOB

#define BUTTON_GPIO_PORT              GPIOB
#define BUTTON_GPIO_PIN               GPIO_Pin_3
#define BUTTON_B2_PIN                 3
#define BUTTONControl_SetClock        RCC_AHB1Periph_GPIOB

static void Delay(volatile uint32_t time)
{
    while(time--);
}

static void Led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(LEDREDControl_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = LEDRED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;

    GPIO_Init(LEDRED_GPIO_PORT, &GPIO_InitStructure);
}

static void Button_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(BUTTONControl_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = BUTTON_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;

    GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure);
}

static void LedControl_SetStatus(GPIO_TypeDef *GPIOx, uint8_t GPIO_PIN, uint8_t Status)
{
    if (Status == GPIO_PIN_SET)
    {
        GPIOx->BSRRL = (1 << GPIO_PIN);
    }

    if (Status == GPIO_PIN_RESET)
    {
        GPIOx->BSRRH = (1 << GPIO_PIN);
    }
}

static uint8_t ButtonRead_Status(GPIO_TypeDef *GPIOx, uint32_t GPIO_PIN)
{
    uint32_t Read_Pin;
    Read_Pin = (GPIOx->IDR >> GPIO_PIN);
    Read_Pin = Read_Pin & 0x01;
    return Read_Pin;
}

int main(void)
{
    uint8_t led_status = 0;

    Led_Init();
    Button_Init();

    while (1)
    {
        if (ButtonRead_Status(BUTTON_GPIO_PORT, BUTTON_B2_PIN) == 0)
        {
            Delay(200000);

            if (ButtonRead_Status(BUTTON_GPIO_PORT, BUTTON_B2_PIN) == 0)
            {
                led_status = !led_status;

                if (led_status)
                {
                    LedControl_SetStatus(LEDRED_GPIO_PORT, LEDRED_PIN, GPIO_PIN_SET);
                }
                else
                {
                    LedControl_SetStatus(LEDRED_GPIO_PORT, LEDRED_PIN, GPIO_PIN_RESET);
                }

                while (ButtonRead_Status(BUTTON_GPIO_PORT, BUTTON_B2_PIN) == 0);
                Delay(200000);
            }
        }
    }
}
