#include <Arduino_FreeRTOS.h>
#include <string.h>
#include <queue.h>

static QueueHandle_t task1_queue;
static QueueHandle_t task2_queue;

void task1() {
  const int PIN = 3;

  for(;;){
      int queued_styrka;
      xQueueReceive(task1_queue, &queued_styrka, 0);

      double formatted_styrka = (double)queued_styrka / 100;
      formatted_styrka *= 255;

      int korrekt_styrka = (int)formatted_styrka;

      analogWrite(PIN, korrekt_styrka);
    
  vTaskDelay(pdMS_TO_TICKS(5000));
  }
}
void task2() {
  const int PIN = 6;

  for(;;){
      int queued_styrka;
      xQueueReceive(task2_queue, &queued_styrka, 0);

      double formatted_styrka = (double)queued_styrka / 100;

      formatted_styrka *= 255;

      int korrekt_styrka = (int)formatted_styrka;

      analogWrite(PIN, korrekt_styrka);
    
  vTaskDelay(pdMS_TO_TICKS(5000));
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

      // CHECK INPUTS
      if(led == 1){
        xQueueSend(task1_queue, &styrka, 0);
      }else if(led == 2){
        xQueueSend(task2_queue, &styrka, 0);
      }
    }
  vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void setup() {
  Serial.begin(9600);
  
  pinMode(3,OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(10, OUTPUT);

  xTaskCreate(task1,"task1", 128 ,NULL, 1, NULL);
  xTaskCreate(task2,"task2", 128 ,NULL, 1, NULL);
  xTaskCreate(task3,"task3", 128 ,NULL, 0, NULL);

  task1_queue = xQueueCreate(5, sizeof(int));
  task2_queue = xQueueCreate(5, sizeof(int));
}

void loop() {
}