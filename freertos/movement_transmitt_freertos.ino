//==========================================================================================================================================================================
//Author: Eshanth Eshwar M
//email: ehwareshanth@gmail.com
//phone: 9150876938
//========================================================================================================================================================================

#include <RH_ASK.h>

#include <SPI.h> 
 
RH_ASK rf_driver;

#include <Arduino_FreeRTOS.h>
#include <queue.h>

void task1(void *param);
void task2(void *param);

TaskHandle_t task1handle;
TaskHandle_t task2handle;

QueueHandle_t queue1;

void setup() {
 
 rf_driver.init();
 xTaskCreate(task1,"task1",128,NULL,1,&task1handle);
 xTaskCreate(task2,"task2",128,NULL,1,&task2handle);
 
 xQueueCreate(1, sizeof(int));

 pinMode(4,INPUT);
digitalWrite(4,HIGH);

 pinMode(5,INPUT);
 digitalWrite(5,HIGH);

 pinMode(6,INPUT);
 digitalWrite(6,HIGH);

 pinMode(7,INPUT);
 digitalWrite(7,HIGH);

 pinMode(8,INPUT);
 digitalWrite(9,HIGH);
}

void loop() {
  

}

void task1(void *param)
{
  (void) param;

  int signal0 = 0;
  int signal1 = 0;
  int signal2 = 0;
  int signal3 = 0;
  int signal4 = 0;
   
   while(1)
   {
    if(digitalRead(4)==HIGH)
    {
      signal0=1;
      xQueueSend(queue1,&signal0,portMAX_DELAY);
    }
     if(digitalRead(5)==HIGH)
    {
      signal1=1;
      xQueueSend(queue1,&signal1,portMAX_DELAY);
    }
     if(digitalRead(6)==HIGH)
    {
      signal2=1;
      xQueueSend(queue1,&signal2,portMAX_DELAY);
    }
     if(digitalRead(7)==HIGH)
    {
      signal3=1;
      xQueueSend(queue1,&signal3,portMAX_DELAY);
    }
     if(digitalRead(8)==HIGH)
    {
      signal4=1;
      xQueueSend(queue1,&signal4,portMAX_DELAY);
    }
   }

}
void task2(void *param)
{
  (void) param;
   int in0 = 0;
   int in1 = 0;
   int in2 = 0;
   int in3 = 0;
   int in4 = 0;

   const char *msg1 = "1";
   const char *msg2 = "2";
   const char *msg3 = "3";
   const char *msg4 = "4";
   const char *msg5 = "5";

   while(1)
   {
    if(xQueueReceive(queue1,&in0,portMAX_DELAY))
    {
      if(in0==1)
      {
        rf_driver.send((uint8_t *)msg1, strlen(msg1));
      }
      
    }
    if(xQueueReceive(queue1,&in1,portMAX_DELAY))
      {
        if(in1==1)
        {
          rf_driver.send((uint8_t *)msg2, strlen(msg2));
        }
      }
      if(xQueueReceive(queue1,&in2,portMAX_DELAY))
      {
        if(in2==1)
        {
          rf_driver.send((uint8_t *)msg3, strlen(msg3));
        }
      }
      if(xQueueReceive(queue1,&in3,portMAX_DELAY))
      {
        if(in3==1)
        {
          rf_driver.send((uint8_t *)msg4, strlen(msg4));
        }
      }
      if(xQueueReceive(queue1,&in4,portMAX_DELAY))
      {
        if(in4==1)
        {
          rf_driver.send((uint8_t *)msg5, strlen(msg5));
        }
      }
   }
}

