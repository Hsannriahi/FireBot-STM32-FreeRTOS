#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "stm32f4xx_usart.h"
#include "misc.h"
#include "stm32f4xx_tim.h"
#include "stm32f4xx_adc.h"


GPIO_InitTypeDef GPIO_3GE2;
TIM_TimeBaseInitTypeDef TIM_TimeBase_3GE2;
TIM_OCInitTypeDef TIM_OCInitStruct_3GE2;
ADC_InitTypeDef ADC_3AGE2;

void GPIO_CONFIG(void) {
	
RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA|RCC_AHB1Periph_GPIOD, ENABLE);
GPIO_3GE2.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1; //3
GPIO_3GE2.GPIO_Mode=GPIO_Mode_IN;
GPIO_Init(GPIOA, &GPIO_3GE2);
	
GPIO_3GE2.GPIO_Pin=GPIO_Pin_12|GPIO_Pin_13 ; //3
GPIO_3GE2.GPIO_Mode=GPIO_Mode_OUT;
GPIO_Init(GPIOD, &GPIO_3GE2);
		// PIN PWM TIMER 2

	
	  GPIO_3GE2.GPIO_Pin = GPIO_Pin_15;
    GPIO_3GE2.GPIO_Mode = GPIO_Mode_AF;
    GPIO_3GE2.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_3GE2.GPIO_PuPd = GPIO_PuPd_UP;
		GPIO_3GE2.GPIO_OType = GPIO_OType_PP; 

    GPIO_Init(GPIOA, &GPIO_3GE2);

	  GPIO_PinAFConfig(GPIOA, GPIO_PinSource15,GPIO_AF_TIM2);
	
	// PIN PWM TIMER 3 PA6
		
	
	  GPIO_3GE2.GPIO_Pin = GPIO_Pin_6;
    GPIO_3GE2.GPIO_Mode = GPIO_Mode_AF;
    GPIO_3GE2.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_3GE2.GPIO_PuPd = GPIO_PuPd_UP;
		GPIO_3GE2.GPIO_OType = GPIO_OType_PP; 

    GPIO_Init(GPIOA, &GPIO_3GE2);

	  GPIO_PinAFConfig(GPIOA, GPIO_PinSource6,GPIO_AF_TIM3);
		
		
	// PIN PWM TIMER 4 PB6
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB , ENABLE);	
	
	  GPIO_3GE2.GPIO_Pin = GPIO_Pin_6;
    GPIO_3GE2.GPIO_Mode = GPIO_Mode_AF;
    GPIO_3GE2.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_3GE2.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOB, &GPIO_3GE2);
		GPIO_PinAFConfig(GPIOB, GPIO_PinSource6,GPIO_AF_TIM4);

// PIN CONTROLE MOTEUR GAUCHE  
  
	  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
	  GPIO_3GE2.GPIO_Pin = GPIO_Pin_4| GPIO_Pin_5;
    GPIO_3GE2.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_Init(GPIOC, &GPIO_3GE2);
		
		
// PIN  CONROLE MOTEUR DROITE 

		GPIO_3GE2.GPIO_Pin=GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_7; 
		GPIO_3GE2.GPIO_Mode=GPIO_Mode_OUT;
		GPIO_Init(GPIOB, &GPIO_3GE2);
		
		
		
		
// PIN ADC (CAPTEUR FLAMME)


	    
	   
	   GPIO_3GE2.GPIO_Pin = GPIO_Pin_3|GPIO_Pin_1|GPIO_Pin_2;
	   GPIO_3GE2.GPIO_Mode = GPIO_Mode_AN;
     GPIO_Init(GPIOC, & GPIO_3GE2);
		 
		 
		
		GPIO_3GE2.GPIO_Pin=GPIO_Pin_7; 
		GPIO_3GE2.GPIO_Mode=GPIO_Mode_OUT;
		GPIO_3GE2.GPIO_OType = GPIO_OType_PP;   // Sortie push-pull
    GPIO_3GE2.GPIO_PuPd = GPIO_PuPd_NOPULL; // Pas de pull-up ni pull-down
		GPIO_3GE2.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_Init(GPIOB, &GPIO_3GE2);
		
		GPIO_SetBits(GPIOB, GPIO_Pin_7);
		 
   

}

void PWM_TIM3_CONFIG()
{
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	// Create 50Hz PWM
	// Prescale timer clock from 72MHz to 720kHz by prescaler = 100
	TIM_TimeBase_3GE2.TIM_Prescaler = 1;
	// TIM_Period = (timer_clock / PWM_frequency) - 1
	// TIM_Period = (720kHz / 50Hz) - 1 = 14399
	TIM_TimeBase_3GE2.TIM_Period = 839;
	TIM_TimeBase_3GE2.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBase_3GE2.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBase_3GE2);
	// Start TIM3
	TIM_Cmd(TIM3, ENABLE);
	
	
	TIM_OCInitStruct_3GE2.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStruct_3GE2.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStruct_3GE2.TIM_OCPolarity = TIM_OCPolarity_High;
	// We initialize PWM value with duty cycle of 0%
	TIM_OCInitStruct_3GE2.TIM_Pulse = 0;
	TIM_OC1Init(TIM3, &TIM_OCInitStruct_3GE2);
	TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);	
}

void PWM_TIM4_CONFIG()
{
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
	// Create 50Hz PWM
	// Prescale timer clock from 72MHz to 720kHz by prescaler = 100
	TIM_TimeBase_3GE2.TIM_Prescaler = 1;
	// TIM_Period = (timer_clock / PWM_frequency) - 1
	// TIM_Period = (720kHz / 50Hz) - 1 = 14399
	TIM_TimeBase_3GE2.TIM_Period = 839;
	TIM_TimeBase_3GE2.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBase_3GE2.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM4, &TIM_TimeBase_3GE2);
	// Start TIM4
	TIM_Cmd(TIM4, ENABLE);
	
	
	TIM_OCInitStruct_3GE2.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStruct_3GE2.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStruct_3GE2.TIM_OCPolarity = TIM_OCPolarity_High;
	// We initialize PWM value with duty cycle of 0%
	TIM_OCInitStruct_3GE2.TIM_Pulse = 0;
	TIM_OC1Init(TIM4, &TIM_OCInitStruct_3GE2);
	TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Enable);
}
void PWM_TIM2_CONFIG()
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	// Create 50Hz PWM
	// Prescale timer clock from 72MHz to 720kHz by prescaler = 100
	TIM_TimeBase_3GE2.TIM_Prescaler = 1679;
	// TIM_Period = (timer_clock / PWM_frequency) - 1
	// TIM_Period = (720kHz / 50Hz) - 1 = 14399
	TIM_TimeBase_3GE2.TIM_Period = 999;
	TIM_TimeBase_3GE2.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBase_3GE2.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBase_3GE2);
	// Start TIM4
	TIM_Cmd(TIM2, ENABLE);
	TIM_OCInitStruct_3GE2.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStruct_3GE2.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStruct_3GE2.TIM_OCPolarity = TIM_OCPolarity_High;
	// We initialize PWM value with duty cycle of 0%
	TIM_OCInitStruct_3GE2.TIM_Pulse = 0;
	TIM_OC1Init(TIM2, &TIM_OCInitStruct_3GE2);
	TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);
}

void ADC_CONFIG()
{
	
	 // Configuration de ADC 
		 RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE); 
		 ADC_3AGE2.ADC_Resolution=ADC_Resolution_12b  ;
		 ADC_3AGE2.ADC_ContinuousConvMode=DISABLE;
		 ADC_3AGE2.ADC_DataAlign=ADC_DataAlign_Right;
		 ADC_3AGE2.ADC_NbrOfConversion=1;
		 ADC_3AGE2.ADC_ExternalTrigConv=ADC_ExternalTrigConvEdge_None;
		 ADC_Init(ADC1, &ADC_3AGE2);
		 ADC_Cmd(ADC1, ENABLE);
	
}

