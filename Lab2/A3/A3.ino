#include <Arduino_FreeRTOS.h>

void busyWait(unsigned long ms) {
  unsigned long delay = millis() + ms;  // Current time in ms + delay in ms
  while (millis() < delay) {
    // Do nothing
  }
}

void task1() {
 busyWait(1000); 
 digitalWrite(12, LOW);
digitalWrite(12, HIGH);

  busyWait(3000);

  
 
}
void task2() {
   busyWait(1000); 
 digitalWrite(11, LOW);
digitalWrite(11, HIGH);

  busyWait(3000);

}

void setup() {
  pinMode(11,OUTPUT);
  pinMode(12, OUTPUT);
  xTaskCreate(task1,"task1", 128 ,NULL, 1, NULL);
  xTaskCreate(task2,"task2", 128 ,NULL, 1, NULL);
}

void loop() {
 
}