/* File name: main.c
 *
 * Description:
 * Thực hành cấu hình vào ra trạng thái trên
các chân GPIO
 *
 * Last Changed: Febuaary 23, 2026
 */

/******************************************************************************/
/*                              INCLUDE FILES                                 */
/******************************************************************************/
#include <stdint.h>
#include <stdint.h>
#include <stm32f401re.h>
#include "stm32f401re_gpio.h"
#include "stm32f401re_rcc.h"

/******************************************************************************/
/*                     PRIVATE TYPES and DEFINITIONS                          */
/******************************************************************************/

#define LED_GREEN_PORT      GPIOA
#define LED_GREEN_PIN       GPIO_Pin_0

#define BUZZER_PORT         GPIOC
#define BUZZER_PIN          GPIO_Pin_9

#define BUTTON_PORT         GPIOB
#define BUTTON_PIN          GPIO_Pin_3

#define BUTTON_PRESS        0

/******************************************************************************/
/*                              PRIVATE DATA                                  */
/******************************************************************************/
GPIO_InitTypeDef GPIO_InitStructure;

/******************************************************************************/
/*                            PRIVATE FUNCTIONS                               */
/******************************************************************************/
void delay(void)
{
    for (volatile int i = 0; i < 500000; i++);
}

void Led_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin = LED_GREEN_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    GPIO_Init(LED_GREEN_PORT, &GPIO_InitStructure);
}

void Buzzer_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Pin = BUZZER_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    GPIO_Init(BUZZER_PORT, &GPIO_InitStructure);
}

void ButtonB2_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin = BUTTON_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    GPIO_Init(BUTTON_PORT, &GPIO_InitStructure);
}

/******************************************************************************/
/*                            EXPORTED FUNCTIONS                              */
/******************************************************************************/
int main(void)
{
    Led_Init();
    Buzzer_Init();
    ButtonB2_Init();

    while (1)
    {
        if (GPIO_ReadInputDataBit(BUTTON_PORT, BUTTON_PIN) == BUTTON_PRESS)
        {
            GPIO_SetBits(LED_GREEN_PORT, LED_GREEN_PIN);
            GPIO_SetBits(BUZZER_PORT, BUZZER_PIN);
        }
        else
        {
            GPIO_ResetBits(LED_GREEN_PORT, LED_GREEN_PIN);
            GPIO_ResetBits(BUZZER_PORT, BUZZER_PIN);
        }
    }
}
