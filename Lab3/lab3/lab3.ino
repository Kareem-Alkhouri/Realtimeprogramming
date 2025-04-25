#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include <stdlib.h>
#include <time.h>

typedef struct node{
    int data;
    struct node* next;
}node;


typedef struct linkedList{
    node* head;
    int amountOfNodes;
}linkedList;

typedef struct {
  linkedList *list;
  SemaphoreHandle_t mutex;
  SemaphoreHandle_t amountOfElements;
}MonitorQueue;

static MonitorQueue monitor;
//static linkedList list;

linkedList* createLinkedList(){
    linkedList* newList = malloc(sizeof(linkedList));

    if (newList == NULL){
        Serial.println("MALLOC FAILED");
        return;
    }

    newList->head = NULL;
    newList->amountOfNodes = 0;

    return newList;
}

node* createNode(int data){
    node* newNode = malloc(sizeof(node));
    if (newNode==NULL){
         Serial.println("malloc is failed!");
         return;
    }

    newNode->next = NULL;
    newNode->data = data;

    return newNode;
}

void add(int data, SemaphoreHandle_t mutex, SemaphoreHandle_t amountOfElements ){
  if(xSemaphoreTake(mutex, portMAX_DELAY) == pdTRUE){

    if(monitor.list == NULL){
        Serial.println("list is NULL!");
        return;
    }

    /*
    if(nodeToAdd == NULL){
        Serial.println("node is NULL!");
        return;
    }
    */

    UBaseType_t count = uxSemaphoreGetCount(amountOfElements);
    if(count >= 10){
        Serial.println("LIST IS FULL");
        return;
    }

    node* nodeToAdd = createNode(data);

    if(monitor.list->head == NULL){
        monitor.list->head = nodeToAdd;

        xSemaphoreGive(amountOfElements);
        monitor.list->amountOfNodes++;

    }else{
        node* currentNode = monitor.list->head;

        // LOOP to last element
        while(currentNode->next != NULL){
            currentNode = currentNode->next;
        }

        currentNode->next = nodeToAdd;

        xSemaphoreGive(amountOfElements);
        monitor.list->amountOfNodes++;
    }
    xSemaphoreGive(mutex);
  }
}

int read(SemaphoreHandle_t mutex, SemaphoreHandle_t amountOfElements){
  if(xSemaphoreTake(mutex, portMAX_DELAY) == pdTRUE){
  
    if(monitor.list == NULL){
      Serial.println("LIST IS NULL");
      return;
    }

    UBaseType_t count = uxSemaphoreGetCount(amountOfElements);
    if(count == 0){
      Serial.println("LIST IS EMPTY");
      return;
    }
  
    int dataToReturn = 0;

    if(count == 1){
      node* nodeToRead = monitor.list->head;
      monitor.list->head = NULL;
      dataToReturn = nodeToRead->data;
      free(nodeToRead);

      monitor.list->amountOfNodes--;
      xSemaphoreTake(amountOfElements, portMAX_DELAY);
    }else{
      node* nodeToRead = monitor.list->head;
      monitor.list->head = nodeToRead->next;
      dataToReturn = nodeToRead->data;
      free(nodeToRead);

      monitor.list->amountOfNodes--;
      xSemaphoreTake(amountOfElements, portMAX_DELAY);    
    }

  xSemaphoreGive(mutex);
  return dataToReturn;
  }
}

void producer1(){
  for(;;){
    int r = rand();
    add(r, monitor.mutex, monitor.amountOfElements);

    //Serial.println("producer2: ");
    //Serial.println(r);
    //Serial.println("-------");

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
} 

void producer2(){
  for(;;){
    int r = rand();
    add(r, monitor.mutex, monitor.amountOfElements);

    //Serial.println("producer2: ");
    //Serial.println(r);
    //Serial.println("-------");

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void consumer1(){
  for(;;){
    int number = read(monitor.mutex, monitor.amountOfElements);

    Serial.println("consumer1: ");
    Serial.println(number);
    Serial.println("-------");

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void consumer2(){
  for(;;){
    int number = read(monitor.mutex, monitor.amountOfElements);

    Serial.println("consumer2: ");
    Serial.println(number);
    Serial.println("-------");

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

/*void init(){
  
}*/

void setup(){
  Serial.begin(9600);

  monitor.list = createLinkedList();
  monitor.mutex = xSemaphoreCreateMutex();
  monitor.amountOfElements = xSemaphoreCreateCounting(10,0);

  srand(time(NULL));

  xTaskCreate(producer1,"producer1", 128 ,NULL, 1, NULL);
  xTaskCreate(producer2,"producer2", 128 ,NULL, 1, NULL);

  xTaskCreate(consumer1,"consumer1", 128 ,NULL, 1, NULL);
  xTaskCreate(consumer2,"consumer2", 128 ,NULL, 1, NULL);

  vTaskStartScheduler();
}

void loop(){}