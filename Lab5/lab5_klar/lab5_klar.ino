#include <Arduino_FreeRTOS.h>
#include <IRremote.hpp>
#include <semphr.h>

int const IR_PIN = 2;

int const VANSTER_MOTOR_PIN = 3;
int const VANSTER_STYR1 = 4;
int const VANSTER_STYR2 = 5;
  
int const HOGER_MOTOR_PIN = 11;
int const HOGER_STYR1 = 8;
int const HOGER_STYR2 = 7;

int const trigPin = 10;
int const echoPin = 9;

SemaphoreHandle_t speedMutex;
int VANSTER_MOTOR_HASTIGHET = 0;
int HOGER_MOTOR_HASTIGHET = 0;

void motorSpeed(void *pvParameters){
  for(;;){
    analogWrite(VANSTER_MOTOR_PIN, VANSTER_MOTOR_HASTIGHET);
    analogWrite(HOGER_MOTOR_PIN, HOGER_MOTOR_HASTIGHET);

    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

void irTask(void *pvParameters) {
  for (;;) {
    if (IrReceiver.decode()) {
      IRRawDataType received = IrReceiver.decodedIRData.decodedRawData; 
      if(received != 0){

        switch(received){
          case 0xBB44FF00:
            //Serial.println("A");
            if(xSemaphoreTake(speedMutex, portMAX_DELAY) == pdTRUE){
              VANSTER_MOTOR_HASTIGHET = 0.3*255;
              HOGER_MOTOR_HASTIGHET = 0.3*255;

              xSemaphoreGive(speedMutex);
            }

            break;
          case 0xBF40FF00:
            //Serial.println("B");
            if(xSemaphoreTake(speedMutex, portMAX_DELAY) == pdTRUE){
              VANSTER_MOTOR_HASTIGHET = 0.6*255;
              HOGER_MOTOR_HASTIGHET = 0.6*255;

              xSemaphoreGive(speedMutex);
            }

            break;
          case 0xBC43FF00:
            //Serial.println("C");
            if(xSemaphoreTake(speedMutex, portMAX_DELAY) == pdTRUE){
              VANSTER_MOTOR_HASTIGHET = 255;
              HOGER_MOTOR_HASTIGHET = 255;

              xSemaphoreGive(speedMutex);
            }

            break;
          case 0xE619FF00:
            //Serial.println("UPP");
            digitalWrite(VANSTER_STYR1, HIGH);
            digitalWrite(VANSTER_STYR2, LOW);
    
            digitalWrite(HOGER_STYR1, HIGH);
            digitalWrite(HOGER_STYR2, LOW);

            break;
          case 0xE31CFF00:
            //Serial.println("NER");
            digitalWrite(VANSTER_STYR1, LOW);
            digitalWrite(VANSTER_STYR2, HIGH);
    
            digitalWrite(HOGER_STYR1, LOW);
            digitalWrite(HOGER_STYR2, HIGH);

            break;
          case 0xF30CFF00:
            //Serial.println("VÄNSTER");
            digitalWrite(HOGER_STYR1, HIGH);
            digitalWrite(HOGER_STYR2, LOW);

            digitalWrite(VANSTER_STYR1, LOW);
            digitalWrite(VANSTER_STYR2, LOW);
    
            break;
          case 0xA15EFF00:
            //Serial.println("HÖGER");
            digitalWrite(VANSTER_STYR1, HIGH);
            digitalWrite(VANSTER_STYR2, LOW);

            digitalWrite(HOGER_STYR1, LOW);
            digitalWrite(HOGER_STYR2, LOW);
    
            break;
          case 0xE718FF00:
            //Serial.println("MITTEN");
            
            if(xSemaphoreTake(speedMutex, portMAX_DELAY) == pdTRUE){
              VANSTER_MOTOR_HASTIGHET = 0;
              HOGER_MOTOR_HASTIGHET = 0;

              xSemaphoreGive(speedMutex);
            }

            break;
          case 0xB946FF00:
            //Serial.println("POWER");
            break;
        }
      }
      IrReceiver.resume();
    }
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

void sonicSensor(void *pvParameters){
  for(;;){
    // Send pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Calculate distance
    int duration = pulseIn(echoPin, HIGH);
    int distance = duration * 0.034 / 2;

    // Stop if closer than 20cm
    if(distance < 20){
      if(xSemaphoreTake(speedMutex, portMAX_DELAY) == pdTRUE){
        VANSTER_MOTOR_HASTIGHET = 0;
        HOGER_MOTOR_HASTIGHET = 0;
        xSemaphoreGive(speedMutex);
        //Serial.println("STANNAR!");
      }
    }
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

void setup() {
  Serial.begin(9600);
  
  IrReceiver.begin(IR_PIN);

  pinMode(VANSTER_MOTOR_PIN, OUTPUT);
  pinMode(VANSTER_STYR1, OUTPUT);
  pinMode(VANSTER_STYR2, OUTPUT);
  
  pinMode(HOGER_MOTOR_PIN, OUTPUT);
  pinMode(HOGER_STYR1, OUTPUT);
  pinMode(HOGER_STYR2, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  speedMutex = xSemaphoreCreateMutex();

  xTaskCreate(irTask, "irTask", 128, NULL, 1, NULL);
  xTaskCreate(motorSpeed, "motorSpeed", 64, NULL, 1, NULL);
  xTaskCreate(sonicSensor, "sonicSensor", 64, NULL, 1, NULL);
}

void loop() {
}
