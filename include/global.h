#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"

// Sensor data structure for inter-task communication
typedef struct {
    float temperature;
    float humidity;
} SensorData_t;

// RTOS Queues (replace global data variables)
extern QueueHandle_t xQueueToLED;
extern QueueHandle_t xQueueToNeo;
extern QueueHandle_t xQueueToLCD;
extern QueueHandle_t xQueueToWebServer;
extern QueueHandle_t xQueueToTinyML;

// WiFi configuration
extern String WIFI_SSID;
extern String WIFI_PASS;
extern String CORE_IOT_TOKEN;
extern String CORE_IOT_SERVER;
extern String CORE_IOT_PORT;

extern boolean isWifiConnected;
extern SemaphoreHandle_t xBinarySemaphoreInternet;

// Device control flags
extern bool led_enabled;
extern bool neo_enabled;

// NeoPixel control flag
extern bool neoPixelOn;

// LED control flag
extern bool ledOn;

#endif