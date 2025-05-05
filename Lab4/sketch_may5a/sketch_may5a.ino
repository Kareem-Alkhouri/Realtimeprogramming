#include <Arduino_FreeRTOS.h>
#include <timers.h>
#include <task.h>
#include <queue.h>

#define TIMER_PERIOD pdMS_TO_TICKS(50)

TimerHandle_t pattern1Timer;
TimerHandle_t pattern2Timer;
TimerHandle_t pattern3Timer;
BaseType_t xTimerStarted;
static QueueHandle_t isrQueue;

int PATTERN;
int COUNT1;
int COUNT2;
int COUNT3;

/*
static void Pattern1Callback(TimerHandle_t xTimer){
  switch(COUNT1){
    case 1:
      digitalWrite(13, !digitalRead(13));
      break;
    case 2:
      digitalWrite(12, !digitalRead(12));
      break;
    case 3:
      digitalWrite(11, !digitalRead(11));
      break;
    case 4:
      digitalWrite(10, !digitalRead(10));
      COUNT1 = 0;
      break;
  }

  COUNT1++;
}
*/

static void Pattern2Callback(TimerHandle_t xTimer){
  switch(COUNT2){
    case 1:
      digitalWrite(13, !digitalRead(13));
      break;
    case 2:
      digitalWrite(12, !digitalRead(12));
      break;
    case 3:
      digitalWrite(11, !digitalRead(11));
      break;
    case 4:
      digitalWrite(10, !digitalRead(10));
      break;
    case 5:
      digitalWrite(9, !digitalRead(9));
      break;
    case 6:
      digitalWrite(8, !digitalRead(8));
      break;
    case 7:
      digitalWrite(7, !digitalRead(7));
      break;
    case 8:
      digitalWrite(6, !digitalRead(6));
      break;
    case 9:
      digitalWrite(5, !digitalRead(5));
      COUNT2 = 0;
      break;
  }

  COUNT2++;
}

static void Pattern3Callback(TimerHandle_t xTimer){
  switch(COUNT3){
    case 1:
      digitalWrite(13, !digitalRead(13));

      digitalWrite(12, !digitalRead(12));
      digitalWrite(10, !digitalRead(10));
      digitalWrite(8, !digitalRead(8));
      digitalWrite(6, !digitalRead(6));

      break;
    case 2:
      digitalWrite(11, !digitalRead(11));

      digitalWrite(12, !digitalRead(12));
      digitalWrite(10, !digitalRead(10));
      digitalWrite(8, !digitalRead(8));
      digitalWrite(6, !digitalRead(6));

      break;
    case 3:
      digitalWrite(9, !digitalRead(9));

      digitalWrite(12, !digitalRead(12));
      digitalWrite(10, !digitalRead(10));
      digitalWrite(8, !digitalRead(8));
      digitalWrite(6, !digitalRead(6));

      break;
    case 4:
      digitalWrite(7, !digitalRead(7));

      digitalWrite(12, !digitalRead(12));
      digitalWrite(10, !digitalRead(10));
      digitalWrite(8, !digitalRead(8));
      digitalWrite(6, !digitalRead(6));

      break;
    case 5:
      digitalWrite(5, !digitalRead(5));

      digitalWrite(12, !digitalRead(12));
      digitalWrite(10, !digitalRead(10));
      digitalWrite(8, !digitalRead(8));
      digitalWrite(6, !digitalRead(6));

      COUNT3 = 0;
      break;
  }

  COUNT3++;
}

static void ResetButtons(){
  digitalWrite(13, LOW);
  digitalWrite(12, LOW);
  digitalWrite(10, LOW);
  digitalWrite(9, LOW);
  digitalWrite(8, LOW);
  digitalWrite(7, LOW);
  digitalWrite(6, LOW);
  digitalWrite(5, LOW);
  digitalWrite(4, LOW);
}

void isrButton1(){
  static const uint8_t msg = 1;

  BaseType_t xHigher = pdFALSE;

  xQueueSendFromISR(isrQueue, &msg, &xHigher);

  if(xHigher){
    portYIELD_FROM_ISR();
  }
}

void isrButton2(){
  static const uint8_t msg = 2;

  BaseType_t xHigher = pdFALSE;

  xQueueSendFromISR(isrQueue, &msg, &xHigher);

  if(xHigher){
    portYIELD_FROM_ISR();
  }
}

void isrTask(){
  uint8_t msg;

  for(;;){
    if(xQueueReceive(isrQueue, &msg, portMAX_DELAY) == pdTRUE){
      switch(msg){
        case 1:
          Serial.println("button1");
          ResetButtons();
          COUNT2 = 0;
          xTimerStop(pattern3Timer, 0);
          xTimerStart(pattern2Timer, 0);
          break;
        case 2:
          Serial.println("button2");
          ResetButtons();
          COUNT3 = 0;
          xTimerStop(pattern2Timer, 0);
          xTimerStart(pattern3Timer, 0);
          break;
      }
    }
  }
}

void setup() {
  Serial.begin(9600);

  isrQueue = xQueueCreate(5, sizeof(uint8_t));
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(4, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2), isrButton1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(3), isrButton2, CHANGE);
  //attachInterrupt(digitalPinToInterrupt(4), isrButton, CHANGE);

  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(5, OUTPUT);

  PATTERN = 0;
  COUNT1 = 0;
  COUNT2 = 0;
  COUNT3 = 0;

  //pattern1Timer = xTimerCreate("AutoReload", TIMER_PERIOD, pdTRUE, 0, Pattern1Callback);
  pattern2Timer = xTimerCreate("AutoReload2", TIMER_PERIOD, pdTRUE, 0, Pattern2Callback);
  pattern3Timer = xTimerCreate("AutoReload3", TIMER_PERIOD, pdTRUE, 0, Pattern3Callback);

  //xTimerStarted = xTimerStart(pattern1Timer, 0);
  //xTimerStarted = xTimerStart(pattern2Timer, 0);
  //xTimerStarted = xTimerStart(pattern3Timer, 0);

  xTaskCreate(isrTask, "isrTask", 128, NULL, 0, NULL);

  vTaskStartScheduler();
}

void loop() {
  // put your main code here, to run repeatedly:

}
