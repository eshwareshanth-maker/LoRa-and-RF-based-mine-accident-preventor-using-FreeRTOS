//==========================================================================================================================================================================
//Author: Eshanth Eshwar M
//email: ehwareshanth@gmail.com
//========================================================================================================================================================================

#include <Arduino_FreeRTOS.h>
#include <Queue.h>

#include <SPI.h>
#include <LoRa.h> 
int pot = A0;

#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#define DHTTYPE    DHT11     // DHT 11
#define DHTPIN 2
DHT_Unified dht(DHTPIN, DHTTYPE);
uint32_t delayMS;

#include <Adafruit_ADXL345_U.h>
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified();

void task1(void *param);
void task2(void *param);

TaskHandle_t task1handle;
TaskHandle_t task2handle;

QueueHandle_t queue1;

typedef struct{
  float x;
  float y;
  float z;
  float u;
  float w;
  float r;
} data;


void setup() {
  
  Serial.begin(9600);

   pinMode(pot,INPUT);
  
  while (!Serial);  
  Serial.println("LoRa Sender");

xTaskCreate(task1,"task1",128,1,NULL,&task1handle);
xTaskCreate(task1,"task2",128,1,NULL,&task2handle);
  queue1 = xQueueCreate(10, sizeof(data));
  
  dht.begin();
  sensor_t sensor;
  delayMS = sensor.min_delay / 1000;
  pinMode(6,INPUT);
}

void task1(void *param)
{
  (void) param;
  data sendata;

  sensors_event_t event;
  
  while(1)
  {
     
  dht.temperature().getEvent(&event);
  Serial.print(F("Temperature: "));
  Serial.print(event.temperature);
  Serial.println(F("°C"));
  dht.humidity().getEvent(&event);
  Serial.print(F("Humidity: "));
  Serial.print(event.relative_humidity);
  Serial.println(F("%"));
 
accel.getEvent(&event);
Serial.print("X: "); Serial.print(event.acceleration.x); Serial.print("");
Serial.print("Y: "); Serial.print(event.acceleration.y); Serial.print("");
Serial.print("Z: "); Serial.print(event.acceleration.z); Serial.print("");
Serial.println("m/s^2 ");

  delay(delayMS);

  sendata.x = event.temperature;
  sendata.y = event.relative_humidity;

  sendata.z = analogRead(11);

  sendata.u =  event.acceleration.x;
  sendata.w =  event.acceleration.y;
  sendata.r =  event.acceleration.z;
  
xQueueSend(queue1,&sendata,portMAX_DELAY);
vTaskDelay(200 / portTICK_PERIOD_MS);

}
  
}

void task2(void *param)
{
  (void) param;
  data receivedata;

  while(1)
  {
     if(xQueueReceive(queue1,&receivedata,portMAX_DELAY))
     {
      LoRa.beginPacket();  
  LoRa.print(receivedata.x);
  delay(50);
  LoRa.print(receivedata.y);
  delay(50);
  LoRa.print(receivedata.z);
  delay(50);
  LoRa.print(receivedata.u);
  delay(50);
  LoRa.print(receivedata.w);
  delay(50);
  LoRa.print(receivedata.r);
  delay(50);
  LoRa.endPacket();
  delay(50);
     }
     
  }
}

void loop() {
  // put your main code here, to run repeatedly:

}
