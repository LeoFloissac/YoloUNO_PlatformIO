#include "global.h"

// RTOS Queues for inter-task communication
QueueHandle_t xQueueToLED = NULL;
QueueHandle_t xQueueToNeo = NULL;
QueueHandle_t xQueueToLCD = NULL;
QueueHandle_t xQueueToWebServer = NULL;
QueueHandle_t xQueueToTinyML = NULL;

// WiFi configuration
String WIFI_SSID;
String WIFI_PASS;
String CORE_IOT_TOKEN;
String CORE_IOT_SERVER;
String CORE_IOT_PORT;

String ssid = "ESP32-YOUR NETWORK HERE!!!";
String password = "12345678";
String wifi_ssid = "abcde";
String wifi_password = "123456789";
boolean isWifiConnected = false;
SemaphoreHandle_t xBinarySemaphoreInternet = xSemaphoreCreateBinary();

// NeoPixel control flag
bool neoPixelOn = true;

// LED control flag
bool ledOn = true;