#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void vContinuousProcessingTask(void *pvParameters);
void vPeriodicTask(void *pvParameters);

const char *pcTextForTask1 = "Continuous task 1 running\r\n";
const char *pcTextForTask2 = "Continuous task 2 running\r\n";
const char *pcTextForPeriodicTask = "Periodic task is running\r\n";

void setup()
{
    Serial.begin(9600);

    xTaskCreate(vContinuousProcessingTask, "Task 1", 2000, (void *)pcTextForTask1, 1, NULL);
    xTaskCreate(vContinuousProcessingTask, "Task 2", 2000, (void *)pcTextForTask2, 1, NULL);
    xTaskCreate(vPeriodicTask, "Task 3", 2000, (void *)pcTextForPeriodicTask, 2, NULL);

    vTaskStartScheduler();
}

void vContinuousProcessingTask(void *pvParameters)
{
    char *pcTaskName = (char *)pvParameters;
    for (;;)
    {
        Serial.print(pcTaskName);
        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}

void vPeriodicTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    char *pcTaskName = (char *)pvParameters;
    for (;;)
    {
        Serial.print(pcTaskName);
        vTaskDelayUntil(&xLastWakeTime, 500 / portTICK_PERIOD_MS);
    }
}

void loop() {}
