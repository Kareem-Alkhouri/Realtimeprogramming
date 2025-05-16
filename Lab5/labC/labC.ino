#include <Arduino_FreeRTOS.h>
#include <IRremote.hpp>

int const VANSTER_MOTOR_PIN = 3;
int const VANSTER_STYR1 = 4;
int const VANSTER_STYR2 = 5;
  
int const HOGER_MOTOR_PIN = 11;
int const HOGER_STYR1 = 7;
int const HOGER_STYR2 = 8;

void irTask() {
  int const VANSTER_MOTOR_PIN = 3;

  for (;;) {
    if (IrReceiver.decode()) {
      IRRawDataType received = IrReceiver.decodedIRData.decodedRawData; 
      if(received != 0){

      switch(received){
        case 0xBB44FF00:
          Serial.println("A");
          break;
        case 0xBF40FF00:
          Serial.println("B");
          
          digitalWrite(HOGER_STYR1, LOW);
          digitalWrite(HOGER_STYR2, HIGH);
  
          analogWrite(VANSTER_MOTOR_PIN, 0);
          analogWrite(HOGER_MOTOR_PIN, 255);
          break;
        case 0xBC43FF00:
          Serial.println("C");
          break;
        case 0xE619FF00:
          Serial.println("UPP");
          
          digitalWrite(VANSTER_STYR1, HIGH);
          digitalWrite(VANSTER_STYR2, LOW);
  
          digitalWrite(HOGER_STYR1, HIGH);
          digitalWrite(HOGER_STYR2, LOW);
          analogWrite(VANSTER_MOTOR_PIN, 255);
          analogWrite(HOGER_MOTOR_PIN, 255);
          break;
        case 0xE31CFF00:
          Serial.println("NER");
          
          digitalWrite(VANSTER_STYR1, LOW);
          digitalWrite(VANSTER_STYR2, HIGH);
  
          digitalWrite(HOGER_STYR1, LOW);
          digitalWrite(HOGER_STYR2, HIGH);
          analogWrite(VANSTER_MOTOR_PIN, 255);
          analogWrite(HOGER_MOTOR_PIN, 255);
          break;
        case 0xF30CFF00:
          Serial.println("VÄNSTER");
          
          digitalWrite(HOGER_STYR1, HIGH);
          digitalWrite(HOGER_STYR2, LOW);
  
          analogWrite(VANSTER_MOTOR_PIN, 0);
          analogWrite(HOGER_MOTOR_PIN, 255);
          break;
        case 0xA15EFF00:
          Serial.println("HÖGER");
          
          digitalWrite(VANSTER_STYR1, HIGH);
          digitalWrite(VANSTER_STYR2, LOW);
  
          analogWrite(VANSTER_MOTOR_PIN, 255);
          analogWrite(HOGER_MOTOR_PIN, 0);
          break;
        case 0xE718FF00:
          Serial.println("MITTEN");
          
          analogWrite(VANSTER_MOTOR_PIN, 0);
          analogWrite(HOGER_MOTOR_PIN, 0);
          break;
        case 0xB946FF00:
          Serial.println("POWER");
          break;
        }
      }

      IrReceiver.resume();
    }
  }
}

void setup() {
  Serial.begin(9600);

  int const IR_PIN = 2;
  
  IrReceiver.begin(IR_PIN);

  pinMode(VANSTER_MOTOR_PIN, OUTPUT);
  pinMode(VANSTER_STYR1, OUTPUT);
  pinMode(VANSTER_STYR2, OUTPUT);
  
  
  pinMode(HOGER_MOTOR_PIN, OUTPUT);
  pinMode(HOGER_STYR1, OUTPUT);
  pinMode(HOGER_STYR2, OUTPUT);
  

  
  

  xTaskCreate(irTask, "irTask", 256, NULL, 1, NULL);
}

void loop() {
}
