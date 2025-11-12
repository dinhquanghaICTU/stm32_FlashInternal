#include <HARDWARE.h>
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"


static GPIO_TypeDef* led_ports[HW_MAX_LED] = {LED_4G_PORT, LED_STT_PORT};
static uint16_t led_pins[HW_MAX_LED] = {LED_4G_PIN, LED_STT_PIN};


void hw_led_config(uint8_t index)
{
    if(index >= HW_MAX_LED) return;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = led_pins[index];
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(led_ports[index], &GPIO_InitStruct);

    GPIO_ResetBits(led_ports[index], led_pins[index]);
}


void hw_led_write(uint8_t index, uint8_t state)
{
    if(index >= HW_MAX_LED) return;

    if(state == LED_ON)
        GPIO_SetBits(led_ports[index], led_pins[index]);
    else
        GPIO_ResetBits(led_ports[index], led_pins[index]);
}
