#include "stdio.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "stm32f4xx_usart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <string.h>
#include "stm32f4xx_tim.h"
#include "stm32f4xx_adc.h"


void GPIO_CONFIG(void);
void USART_CONFIG(void);
void USART_IRQ(void);
void sendUSART(USART_TypeDef *USARTx, volatile char *s);
void PWM_TIM3_CONFIG();
void PWM_TIM4_CONFIG();
void PWM_TIM2_CONFIG();
void ADC_CONFIG();


int16_t received_char_counter = 0;
int16_t sent_char_counter = 0;
char str[50]; 
char s[100] ="Le robot est pret a etre commander ";
int i=0;


xQueueHandle uartQueue; 
xQueueHandle flameQueue;
xQueueHandle pompeQueue;

static void tache1(void *pvParameters);
static void tache2(void *pvParameters);
static void tache3(void *pvParameters);
static void tache4(void *pvParameters);



int main(void) {
	GPIO_CONFIG();
	USART_CONFIG();
	USART_IRQ();
	PWM_TIM3_CONFIG();
	PWM_TIM4_CONFIG();
	PWM_TIM2_CONFIG();
  ADC_CONFIG();

  xTaskCreate(tache1, "tache1", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
	xTaskCreate(tache2, "tache2", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
  xTaskCreate(tache3, "tache3", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
	xTaskCreate(tache4, "tache4", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

   uartQueue = xQueueCreate(5, sizeof(str));  
	 flameQueue = xQueueCreate(5, sizeof(str)); 
	 pompeQueue = xQueueCreate(5, sizeof(str));

	
    if (uartQueue == NULL) {
        while (1);  
    }
		if (flameQueue  == NULL) {
        while (1);  
    }
		if (pompeQueue  == NULL) {
        while (1);  
    }
	

    
	sendUSART(USART2, s);  
  vTaskStartScheduler(); 

    for(;;);
}

void USART2_IRQHandler(void) {
    
    if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET) {
        
        s[received_char_counter++] = USART_ReceiveData(USART2);

        
        if ((s[received_char_counter - 1] == '\n') || (s[received_char_counter - 1] == '\r')) {
            s[received_char_counter] = '\0'; 
            received_char_counter = 0;

            
            portBASE_TYPE xHigherPriorityTaskWoken = pdFALSE;
            xQueueSendFromISR(uartQueue, s, &xHigherPriorityTaskWoken);
					   xQueueSendFromISR(pompeQueue, s, &xHigherPriorityTaskWoken);

           
           portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
        }
    }
}


static void tache1(void *pvParameters) {
    
  char receivedMessage[50];

    for (;;) {
                  GPIO_ToggleBits(GPIOD, GPIO_Pin_12);
        if (xQueueReceive(uartQueue, receivedMessage, portMAX_DELAY) == pdPASS) {
            
            if (strchr(receivedMessage, 'A') != NULL) {  
                 TIM_SetCompare1(TIM3,800);
	               TIM_SetCompare1(TIM4,800);
              
							
							
							GPIO_SetBits(GPIOC, GPIO_Pin_4);
							GPIO_ResetBits(GPIOC, GPIO_Pin_5);
							
							GPIO_SetBits(GPIOB, GPIO_Pin_4);
							GPIO_ResetBits(GPIOB, GPIO_Pin_5);
							vTaskDelay(2000);  
		
							GPIO_ResetBits(GPIOC, GPIO_Pin_5);
							GPIO_ResetBits(GPIOC, GPIO_Pin_4);
							GPIO_ResetBits(GPIOB, GPIO_Pin_5);
							GPIO_ResetBits(GPIOB, GPIO_Pin_4);
							
							sendUSART(USART2,"Notification : Action reussie ,Le robot a avance avec succes \r"); 
						}
						if (strchr(receivedMessage, 'R') != NULL) {  
                 TIM_SetCompare1(TIM3,800);
								TIM_SetCompare1(TIM4,800);
              
							GPIO_ToggleBits(GPIOD, GPIO_Pin_12);
							
							GPIO_SetBits(GPIOC, GPIO_Pin_5);
							GPIO_ResetBits(GPIOC, GPIO_Pin_4);
							
							GPIO_SetBits(GPIOB, GPIO_Pin_5);
							GPIO_ResetBits(GPIOB, GPIO_Pin_4);
							vTaskDelay(2000);  
		
							GPIO_ResetBits(GPIOC, GPIO_Pin_5);
							GPIO_ResetBits(GPIOC, GPIO_Pin_4);
							GPIO_ResetBits(GPIOB, GPIO_Pin_5);
							GPIO_ResetBits(GPIOB, GPIO_Pin_4);
							
							sendUSART(USART2,"Notification : Action reussie ,Le robot a recule avec succes \r"); 
							
							
						}
							if (strchr(receivedMessage, 'D') != NULL) {  
                 TIM_SetCompare1(TIM3,500);
								TIM_SetCompare1(TIM4,800);
              
							GPIO_ToggleBits(GPIOD, GPIO_Pin_12);
							
							GPIO_SetBits(GPIOC, GPIO_Pin_4);
							GPIO_ResetBits(GPIOC, GPIO_Pin_5);
							
							GPIO_SetBits(GPIOB, GPIO_Pin_4);
							GPIO_ResetBits(GPIOB, GPIO_Pin_5);
							vTaskDelay(2000);  
		
							GPIO_ResetBits(GPIOC, GPIO_Pin_5);
							GPIO_ResetBits(GPIOC, GPIO_Pin_4);
							GPIO_ResetBits(GPIOB, GPIO_Pin_5);
							GPIO_ResetBits(GPIOB, GPIO_Pin_4);
								
								
							sendUSART(USART2,"Notification : Action reussie ,Le robot a tourne avec succes \r"); 
							}
								if (strchr(receivedMessage, 'G') != NULL) {  
                 TIM_SetCompare1(TIM3,800);
								TIM_SetCompare1(TIM4,500);
              
							GPIO_ToggleBits(GPIOD, GPIO_Pin_12);
							
							GPIO_SetBits(GPIOC, GPIO_Pin_4);
							GPIO_ResetBits(GPIOC, GPIO_Pin_5);
							
							GPIO_SetBits(GPIOB, GPIO_Pin_4);
							GPIO_ResetBits(GPIOB, GPIO_Pin_5);
							vTaskDelay(2000);  
		
							GPIO_ResetBits(GPIOC, GPIO_Pin_5);
							GPIO_ResetBits(GPIOC, GPIO_Pin_4);
							GPIO_ResetBits(GPIOB, GPIO_Pin_5);
							GPIO_ResetBits(GPIOB, GPIO_Pin_4);
							 
							
							sendUSART(USART2,"Notification : Action reussie ,Le robot a tourne avec succes \r"); 
      
							
							
            }
					
        
				 vTaskDelay(1000); 
    }
	}

}
						
static void tache2(void *pvParameters) {
    

    for(;;) 
	  {
			   char receivedMessage1[50];
			
         GPIO_ToggleBits(GPIOD, GPIO_Pin_13);
   
        
        if (xQueueReceive(flameQueue , receivedMessage1, portMAX_DELAY) == pdPASS) {
           
            if (strstr(receivedMessage1, "D4") != NULL) {  
                  	TIM_SetCompare1(TIM2,25);

            }
						if (strstr(receivedMessage1, "D3") != NULL) {  
                	TIM_SetCompare1(TIM2,75);

            }
						if (strstr(receivedMessage1, "D5") != NULL) {  
                	TIM_SetCompare1(TIM2,125);

            }
        }
				 vTaskDelay(1000); 
    }
       
 }

 static void tache3(void *pvParameters) 
{
	 unsigned int valeur_flamme_D3, valeur_flamme_D4, valeur_flamme_D5;
   char notification[3];
    
    for(;;)
	 {
		  
		  
		  
			ADC_RegularChannelConfig(ADC1,13,1,ADC_SampleTime_3Cycles); 
		  vTaskDelay(1); 
		  ADC_SoftwareStartConv(ADC1);
			while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC)==RESET); 
			valeur_flamme_D3=ADC_GetConversionValue(ADC1) ;
		 
		  vTaskDelay(500);
		 
		  ADC_RegularChannelConfig(ADC1,11,1,ADC_SampleTime_3Cycles);
      vTaskDelay(1);  
			ADC_SoftwareStartConv(ADC1);
			while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC)==RESET); 
			valeur_flamme_D4=ADC_GetConversionValue(ADC1) ;
		 
			vTaskDelay(500);
			ADC_RegularChannelConfig(ADC1,12,1,ADC_SampleTime_3Cycles); 
		  vTaskDelay(1); 
			ADC_SoftwareStartConv(ADC1);
			while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC)==RESET); 
			valeur_flamme_D5=ADC_GetConversionValue(ADC1) ;
			
			
        if (valeur_flamme_D3 >= valeur_flamme_D4 && valeur_flamme_D3 >= valeur_flamme_D5 && valeur_flamme_D3 >= 3000)
        {
            strcpy(notification, "D3");
					  
					  sendUSART(USART2,"Urgent: flamme detecte au centre  \r"); 
        }
        else if (valeur_flamme_D4 >= valeur_flamme_D3 && valeur_flamme_D4 >= valeur_flamme_D5 && valeur_flamme_D4 >= 3000)
        {
            strcpy(notification, "D4");
					   sendUSART(USART2,"Urgent: flamme detecte a droite \r"); 
        }
        else if (valeur_flamme_D5 >= valeur_flamme_D3 && valeur_flamme_D5 >= valeur_flamme_D4 && valeur_flamme_D5 >= 3000)
        {
            strcpy(notification, "D5");
					   sendUSART(USART2,"Urgent: flamme detecte a gauche \r"); 
        }
       
				
          portBASE_TYPE xHigherPriorityTaskWoken = pdFALSE;
          xQueueSendFromISR(flameQueue,notification, &xHigherPriorityTaskWoken);

         
           portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
       
		 
		  vTaskDelay(1000); 
	 }
	
}


 static void tache4(void *pvParameters) 
{
	 
      
  char receivedMessage[50];
	

    for (;;) 
	  {
               
        if (xQueueReceive(pompeQueue, receivedMessage, portMAX_DELAY) == pdPASS)
				{
            
            if (strchr(receivedMessage, 'P') != NULL) 
						{
							  GPIO_ToggleBits(GPIOB,GPIO_Pin_7);
							 
							  if (GPIO_ReadOutputDataBit(GPIOB,GPIO_Pin_7)==0)
									sendUSART(USART2,"Notification : Action reussie , Pompe en marche \r"); 
								else
									sendUSART(USART2,"Notification : Action reussie , Pompe en arret \r"); 
						}
		   }
					 vTaskDelay(1000);	
	  }
}
 

 
