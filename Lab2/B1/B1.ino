#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include <string.h>

SemaphoreHandle_t xMutex;

int SHARED_LED = -1;
int SHARED_STYRKA = -1;

void task1() {
  const int PIN = 11;

  for(;;){
    if(xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE){
      if(SHARED_LED == 1){
        double formatted_styrka = (double)SHARED_STYRKA / 100;
        formatted_styrka *= 255;
        int korrekt_styrka = (int)formatted_styrka;

        analogWrite(PIN, korrekt_styrka);

        SHARED_LED = -1;
        SHARED_STYRKA = -1;
      }
      xSemaphoreGive(xMutex);
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void task2() {
  const int PIN = 6;

  for(;;){
    if(xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE){
      if(SHARED_LED == 2){
        double formatted_styrka = (double)SHARED_STYRKA / 100;
        formatted_styrka *= 255;
        int korrekt_styrka = (int)formatted_styrka;

        analogWrite(PIN, korrekt_styrka);

        SHARED_LED = -1;
        SHARED_STYRKA = -1;
      }
      xSemaphoreGive(xMutex);
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void task3() {
  for(;;){
    if(Serial.available()){
      String input = Serial.readString();
      input.trim();

      char buf[2];
      buf[0] = input[0];
      buf[1] = '\0';
      int led = atoi(buf);

      char buf2[3];
      buf2[0] = input[2];
      buf2[1] = input[3];
      buf2[2] = '\0';
      int styrka = atoi(buf2);

      if((led == 1 || led == 2)){
        if(xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE){
          SHARED_LED = led;
          SHARED_STYRKA = styrka;
          xSemaphoreGive(xMutex);
        }
      }
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(3, OUTPUT);
  pinMode(6, OUTPUT);

  xMutex = xSemaphoreCreateMutex();

  if(xMutex != NULL){
    xTaskCreate(task1, "task1", 128, NULL, 1, NULL);
    xTaskCreate(task2, "task2", 128, NULL, 1, NULL);
    xTaskCreate(task3, "task3", 128, NULL, 0, NULL);
  }
}

void loop() {}
