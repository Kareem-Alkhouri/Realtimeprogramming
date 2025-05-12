#include <Arduino_FreeRTOS.h>
#include <IRremote.hpp>

void irTask() {
  int const VANSTER_MOTOR_PIN = 3;

  for (;;) {
    if (IrReceiver.decode()) {
      IRRawDataType received = IrReceiver.decodedIRData.decodedRawData; 
      if(received != 0){
      //Serial.print("IR code = 0x");
      //Serial.println(received, HEX);

      switch(received){
        case 0xBB44FF00:
          Serial.println("A");
          break;
        case 0xBF40FF00:
          Serial.println("B");
          break;
        case 0xBC43FF00:
          Serial.println("C");
          break;
        case 0xE619FF00:
          Serial.println("UPP");
          break;
        case 0xE31CFF00:
          Serial.println("NER");
          break;
        case 0xF30CFF00:
          Serial.println("VÄNSTER");
          break;
        case 0xA15EFF00:
          Serial.println("HÖGER");
          break;
        case 0xE718FF00:
          Serial.println("MITTEN");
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

  int const VANSTER_MOTOR_PIN = 3;
  int const VANSTER_STYR1 = 4;
  int const VANSTER_STYR2 = 5;

  int const HOGER_MOTOR_PIN = 11;
  int const HOGER_STYR1 = 8;
  int const HOGER_STYR2 = 7;

  IrReceiver.begin(IR_PIN);

  pinMode(VANSTER_MOTOR_PIN, OUTPUT);
  pinMode(VANSTER_STYR1, OUTPUT);
  pinMode(VANSTER_STYR2, OUTPUT);

  pinMode(HOGER_MOTOR_PIN, OUTPUT);
  pinMode(HOGER_STYR1, OUTPUT);
  pinMode(HOGER_STYR2, OUTPUT);

  digitalWrite(VANSTER_STYR1, HIGH);
  digitalWrite(VANSTER_STYR2, LOW);
  analogWrite(VANSTER_MOTOR_PIN, 255);

  /*
  digitalWrite(HOGER_STYR1, HIGH);
  digitalWrite(HOGER_STYR2, LOW);
  analogWrite(HOGER_MOTOR_PIN, 255);
  */

  xTaskCreate(irTask, "irTask", 256, NULL, 1, NULL);
}

void loop() {
}
