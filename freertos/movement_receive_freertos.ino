//==========================================================================================================================================================================
//Author: Eshanth Eshwar M
//email: ehwareshanth@gmail.com
//========================================================================================================================================================================

#include <Arduino_FreeRTOS.h>
#include <queue.h>

#include <RH_ASK.h>

#include <SPI.h> 
 

RH_ASK rf_driver;
 
void task0(void *param);
void task1(void *param);


TaskHandle_t task1handle;

TaskHandle_t task0handle;


QueueHandle_t button;


void setup() {


  pinMode(12,OUTPUT);
  pinMode(11,OUTPUT);
  pinMode(10,OUTPUT);
  pinMode(9,OUTPUT);

   Serial.begin(9600);
   rf_driver.init();
   xTaskCreate(task1,"task1",128,NULL,1,&task1handle);
  
   xTaskCreate(task0,"task0",128,NULL,1,&task0handle);

   button = xQueueCreate(1, sizeof(int));
   



}

void loop() {


}

void task0(void *param)
{
  (void) param;
  int state0=0;
  int state1=0;
  int state2=0;
  int state3=0;
  int state4=0;
  while(1)
  {
        uint8_t buf[1];
    uint8_t buflen = sizeof(buf);
    String x="";
    
    if (rf_driver.recv(buf, &buflen))
    {
      int i;
      
      Serial.print("Message Received: ");
      x=((String)(char*)buf);
      x.trim();
      Serial.println(x+ " :"+x.length());
     if(x=="1")
     {
      state0 = 1;
      xQueueSend(button,&state0,portMAX_DELAY);
     }
     if(x=="2")
     {
      state1 = 1;
      xQueueSend(button,&state1,portMAX_DELAY);
     }
     if(x=="3")
     {
      state2 = 1;
      xQueueSend(button,&state2,portMAX_DELAY);
     }
     if(x=="4")
     {
      state3 = 1;
      xQueueSend(button,&state3,portMAX_DELAY);
     }
     if(x=="5")
     {
      state4 = 1;
      xQueueSend(button,&state4,portMAX_DELAY);
     }
      
  } 

}
}

void task1(void *param)
{
  (void) param;
  int status0=0;
  int status1=0;
  int status2=0;
  int status3=0;
  int status4=0;

  while(1)
  {
    if(xQueueReceive(button,&status1,portMAX_DELAY))
    {
      if(status1==1); //forward
      {
       digitalWrite(12,HIGH);
       digitalWrite(11,LOW);
       digitalWrite(10,HIGH);
       digitalWrite(9,LOW);
      }
    }
    if(xQueueReceive(button,&status2,portMAX_DELAY))
    {
      if(status2==1)//backward
      {
       digitalWrite(12,LOW);
       digitalWrite(11,HIGH);
       digitalWrite(10,LOW);
       digitalWrite(9,HIGH);

      }
      
    }
    if(xQueueReceive(button,&status3,portMAX_DELAY))
    {
      if(status3==1)//right
      {
        digitalWrite(12,LOW);
        digitalWrite(11,HIGH);
        digitalWrite(10,HIGH);
        digitalWrite(9,LOW);
      }
    }
    if(xQueueReceive(button,&status4,portMAX_DELAY))
    {
      if(status4==1)//left
      {
        digitalWrite(12,HIGH);
        digitalWrite(11,LOW);
        digitalWrite(10,LOW);
        digitalWrite(11,HIGH);
      }
    }
    if(xQueueReceive(button,&status0,portMAX_DELAY))
    {
      if(status0==0)//stop
      {
        digitalWrite(12,LOW);
        digitalWrite(11,LOW);
        digitalWrite(10,LOW);
        digitalWrite(9,LOW);
      }
    }
  }
}

