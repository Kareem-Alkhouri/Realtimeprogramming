#include <Arduino_FreeRTOS.h>
#include <string.h>

/*void busyWait(unsigned long ms) {
  unsigned long delay = millis() + ms;  // Current time in ms + delay in ms
  while (millis() < delay) {
    // Do nothing
  }
}*/

int SHARED_LED = -1;
int SHARED_STYRKA = -1;

void task1() {
  const int PIN = 3;

  for(;;){
    if(SHARED_LED == 1){
      Serial.println("task1");

      Serial.println("shared");
      Serial.println(SHARED_STYRKA);

      double formatted_styrka = (double)SHARED_STYRKA / 100;
      formatted_styrka *= 255;

      Serial.println("formatted");
      Serial.println(formatted_styrka);

      int korrekt_styrka = (int)formatted_styrka;

      Serial.println("korrekt_styurka");
      Serial.println(korrekt_styrka);

      analogWrite(PIN, korrekt_styrka);

      SHARED_LED = -1;
      SHARED_STYRKA = -1;
    }
  vTaskDelay(pdMS_TO_TICKS(100));
  }
}
void task2() {
  const int PIN = 6;

  for(;;){
    if(SHARED_LED == 2){
      Serial.println("task2");

      Serial.println("shared");
      Serial.println(SHARED_STYRKA);

      double formatted_styrka = (double)SHARED_STYRKA / 100;
      formatted_styrka *= 255;

      Serial.println("formatted");
      Serial.println(formatted_styrka);

      int korrekt_styrka = (int)formatted_styrka;

      Serial.println("korrekt_styurka");
      Serial.println(korrekt_styrka);

      analogWrite(PIN, korrekt_styrka);

      SHARED_LED = -1;
      SHARED_STYRKA = -1;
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

      //Serial.println("Task:");
      //Serial.println(led);

      char buf2[3];
      buf2[0] = input[2];
      buf2[1] = input[3];
      buf2[2] = '\0';
      int styrka = atoi(buf2);
      
      //Serial.println("Styrka:");
      //Serial.println(styrka);

      // CHECK INPUTS
      if((led == 1 || led == 2)){
        SHARED_LED = led;
        SHARED_STYRKA = styrka;
      }else{
        SHARED_LED = -1;
        SHARED_STYRKA = -1;
      }

      /*Serial.println(input[0]);
      Serial.println(input[1]);
      Serial.println(input[2]);
      Serial.println(input[3]);*/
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
}

void loop() {
}