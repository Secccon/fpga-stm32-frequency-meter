#include "stm32f4xx.h"
#include "stm32f4xx_conf.h"
#include "stm32f4xx_it.h"
#include <stdio.h>
#include "LCD.h"
#include "math.h"
#include "misc.h"


#define CSAH (*((volatile unsigned short *) 0x60040000))
#define CSAL (*((volatile unsigned short *) 0x60040002))
#define CSBH (*((volatile unsigned short *) 0x60040004))
#define CSBL (*((volatile unsigned short *) 0x60040006))
#define CSCH (*((volatile unsigned short *) 0x60040008))
#define CSCL (*((volatile unsigned short *) 0x6004000A))
#define CLR_HIGH()  GPIO_SetBits(GPIOC, GPIO_Pin_4)
#define CLR_LOW() GPIO_ResetBits(GPIOC, GPIO_Pin_4)
#define GATE_HIGH() GPIO_SetBits(GPIOC, GPIO_Pin_5)
#define GATE_LOW() GPIO_ResetBits(GPIOC, GPIO_Pin_5)
#define FSTD 10000000
#define KEY_RAM        (*((volatile unsigned short *) 0x6006000C))


FSMC_NORSRAMInitTypeDef FSMC_NORSRAMInitStructure;
FSMC_NORSRAMTimingInitTypeDef FSMC_NORSRAMTimingInitStructure;
EXTI_InitTypeDef EXTI_InitStructure;
GPIO_InitTypeDef GPIO_InitStructure;
TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
TIM_OCInitTypeDef TIM_OCInitStructure;
TIM_BDTRInitTypeDef TIM_BDTRInitStructure;
NVIC_InitTypeDef   NVIC_InitStructure;


u8 keycode=0x01;
u16 gatetimer=200;
u16 count1=0;
u32 Frequent=0;
u32 DutyCycle=0;
u8 flag=0;
double result=0;


void FSMC_init(void);
void GetFrequent();
void EXTI_init(void);
void TIM7_init(void);
void TIM7INT_init(void);
void delay_ms(volatile u16 time);
void ShowFrequent();
void GPIO_Configuration(void);

int main(void)
{
    SystemInit();
    FSMC_init();
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);


    EXTI_init();
    TIM7_init();
    TIM7INT_init();
    GPIO_Configuration();

    LCD_Init9488();
    LCD_ShowChineseStringBig(150,250,0,6,CYAN);
    LCD_ShowChineseStringBig(120,180,3,2,CYAN);
    LCD_ShowChineseStringBig(120,120,12,2,CYAN);
    LCD_ShowChineseStringBig(120,60,9,3,CYAN);
    LCD_ShowChineseStringBig(120,0,6,1,CYAN);
    LCD_ShowStringBig(170,0,"K0",CYAN);
    LCD_ShowChineseStringBig(220,0,7,2,CYAN);
    LCD_ShowChineseStringBig(300,0,12,2,CYAN);
    LCD_ShowStringBig(250,120,"1Hz-1KHz",YELLOW);


    while(1)
    {
        GetFrequent();
        ShowFrequent();
    }

}


void GPIO_Configuration(void)
{
      RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
      GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
      GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
      GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
      GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
      GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4;
      GPIO_Init(GPIOC, &GPIO_InitStructure);

}
void FSMC_init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB|RCC_AHB1Periph_GPIOE|RCC_AHB1Periph_GPIOD,ENABLE);
    RCC_AHB3PeriphClockCmd(RCC_AHB3Periph_FSMC, ENABLE);


    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_25MHz;

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 |
                            GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12 |
                            GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOE, &GPIO_InitStructure);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource7, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource8, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource9, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource10, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource11, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource12, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource13, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource14, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource15, GPIO_AF_FSMC);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_4 |
                            GPIO_Pin_5 | GPIO_Pin_8 | GPIO_Pin_9 |
                            GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12 |
                                GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource0, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource1, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource4, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource5, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource8, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource9, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource10, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource11, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource12, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource14, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource15, GPIO_AF_FSMC);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource7, GPIO_AF_FSMC);


    FSMC_NORSRAMTimingInitStructure.FSMC_AddressSetupTime = 7;
    FSMC_NORSRAMTimingInitStructure.FSMC_AddressHoldTime = 4;
    FSMC_NORSRAMTimingInitStructure.FSMC_DataSetupTime = 10;
    FSMC_NORSRAMTimingInitStructure.FSMC_BusTurnAroundDuration = 0;
    FSMC_NORSRAMTimingInitStructure.FSMC_CLKDivision = 4;
    FSMC_NORSRAMTimingInitStructure.FSMC_DataLatency = 0;
    FSMC_NORSRAMTimingInitStructure.FSMC_AccessMode = FSMC_AccessMode_B;


    FSMC_NORSRAMInitStructure.FSMC_Bank = FSMC_Bank1_NORSRAM1;
    FSMC_NORSRAMInitStructure.FSMC_DataAddressMux = FSMC_DataAddressMux_Enable;
    FSMC_NORSRAMInitStructure.FSMC_MemoryType = FSMC_MemoryType_NOR;
    FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth = FSMC_MemoryDataWidth_16b;
    FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode = FSMC_BurstAccessMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity = FSMC_WaitSignalPolarity_Low;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive = FSMC_WaitSignalActive_BeforeWaitState;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignal = FSMC_WaitSignal_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WrapMode = FSMC_WrapMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WriteOperation = FSMC_WriteOperation_Enable;
    FSMC_NORSRAMInitStructure.FSMC_AsynchronousWait = FSMC_AsynchronousWait_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ExtendedMode = FSMC_ExtendedMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WriteBurst = FSMC_WriteBurst_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct = &FSMC_NORSRAMTimingInitStructure;

    FSMC_NORSRAMInit(&FSMC_NORSRAMInitStructure);
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM1, ENABLE);
}

void ShowFrequent()
{
    if(Frequent>=1000000||Frequent==0){
      LCD_ShowStringBig(250,180,"        ",YELLOW);
      LCD_ShowStringBig(250,60,"        ",YELLOW);
    }else{
        if(Frequent<1000){
            result=(double)Frequent;
            LCD_ShowStringBig(370,180," Hz",YELLOW);
        }else{
            result=(double)Frequent/1000;
            LCD_ShowStringBig(370,180,"KHz",YELLOW);
        }
        int a=(int)result;
        int b=(int)((result-a)*100);
        LCD_ShowCharBig(250,180,a/100+'0',YELLOW);
        LCD_ShowCharBig(270,180,a%100/10+'0',YELLOW);
        LCD_ShowCharBig(290,180,a%10+'0',YELLOW);
        LCD_ShowCharBig(310,180,'.',YELLOW);
        LCD_ShowCharBig(330,180,b/10+'0',YELLOW);
        LCD_ShowCharBig(350,180,b%10+'0',YELLOW);

        LCD_ShowCharBig(250,60,DutyCycle/10+'0',YELLOW);
        LCD_ShowCharBig(270,60,DutyCycle%10+'0',YELLOW);
        LCD_ShowCharBig(290,60,'%',YELLOW);
    }
}

void GetFrequent()
{
    u32 A,B,C;
    CLR_HIGH();
    delay_ms(1);
    CLR_LOW();
    delay_ms(1);
    GATE_HIGH();
    count1=0;
    while (count1<gatetimer);
    count1=0;
    GATE_LOW();
    while (count1<gatetimer);
    A=CSAH*65536+CSAL;
    B=CSBH*65536+CSBL;
    C=CSCH*65536+CSCL;
    Frequent = (float)B/(float)A* FSTD;
    DutyCycle = (float)C/(float)A*100;
}

void EXTI_init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOB, EXTI_PinSource0);


    EXTI_InitStructure.EXTI_Line = EXTI_Line0;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
    EXTI_ClearFlag(EXTI_Line0);


    NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x00;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x00;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

void EXTI0_IRQHandler(void)
{
      keycode = KEY_RAM;
      keycode &= 0x0f;
      if(keycode==0x00){
        flag=~flag;
        if(flag){
          LCD_ShowStringBig(250,120,"1KHz-1MHz",YELLOW);
          gatetimer=50;
        }else{
          LCD_ShowStringBig(250,120,"1Hz-1KHz ",YELLOW);
          gatetimer=200;
        }
        keycode=0x01;
      }
      EXTI_ClearITPendingBit(EXTI_Line0);
}

void TIM7_init(void)
{


    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7, ENABLE);
    TIM_TimeBaseStructInit(&TIM_TimeBaseStructure);
    TIM_TimeBaseStructure.TIM_Period =999;
    TIM_TimeBaseStructure.TIM_Prescaler = 839;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM7, &TIM_TimeBaseStructure);
    TIM_ITConfig(TIM7,TIM_IT_Update,ENABLE);
    TIM_Cmd(TIM7, ENABLE);
}

void TIM7INT_init(void)
{
    NVIC_InitStructure.NVIC_IRQChannel =  TIM7_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority =0x01;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

void TIM7_IRQHandler(void)
{
   if(TIM_GetITStatus (TIM7,TIM_IT_Update)!=RESET)
   {
        TIM_ClearITPendingBit(TIM7,TIM_IT_Update);
        count1++;
  }
}

void delay_ms(volatile u16 time)
{
    volatile u16 i = 0;
    while (time--)
    {
      i = 27000;
      while (i--);
    }
}
