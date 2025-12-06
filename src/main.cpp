#include "global.h"

#include "led_blinky.h"
#include "neo_blinky.h"
#include "temp_humi_monitor.h"
// #include "mainserver.h"
#include "tinyml.h"
#include "coreiot.h"

#include "task_check_info.h"
#include "task_toogle_boot.h"
#include "task_wifi.h"
#include "task_webserver.h"
#include "task_core_iot.h"
#include "lcd_display.h"

void setup()
{
  Serial.begin(115200);
  check_info_File(0);

  // Create RTOS Queues for inter-task communication
  xQueueToLED = xQueueCreate(1, sizeof(float));
  xQueueToNeo = xQueueCreate(1, sizeof(float));
  xQueueToLCD = xQueueCreate(1, sizeof(SensorData_t));
  xQueueToWebServer = xQueueCreate(1, sizeof(SensorData_t));
  xQueueToTinyML = xQueueCreate(1, sizeof(SensorData_t));

  if (xQueueToLED == NULL || xQueueToNeo == NULL || xQueueToLCD == NULL || xQueueToWebServer == NULL || xQueueToTinyML == NULL) {
    Serial.println("ERROR: Queue creation failed!");
  } else {
    Serial.println("RTOS Queues created successfully");
  }

  // Configure WiFi for STA mode (Task 6) + AP for web
  WIFI_SSID = "iPhone de Leo";  // Replace with your WiFi SSID
  WIFI_PASS = "leofloissac";  // Replace with your WiFi password
  CORE_IOT_TOKEN = "BkRlfmImMGgeBVOoX8d3";  // Replace with your CoreIOT device token
  CORE_IOT_SERVER = "app.coreiot.io";  // CoreIOT server
  CORE_IOT_PORT = "1883";  // MQTT port

  startAP();  // Start AP for web access
  startSTA();  // Connect to WiFi in STA mode for internet

  // Task 1: LED blink based on temperature
  xTaskCreate(led_blinky, "Task LED Blink", 2048, NULL, 2, NULL);
  // Task 2: NeoPixel color based on humidity
  xTaskCreate(neo_blinky, "Task NEO Blink", 2048, NULL, 2, NULL);
  // Sensor monitoring task
  xTaskCreate(temp_humi_monitor, "Task TEMP HUMI Monitor", 2048, NULL, 2, NULL);
  // Task 3: LCD display with 3 states
  xTaskCreate(lcd_display, "Task LCD Display", 2048, NULL, 2, NULL);
  // Task 4: WebServer in AP mode with real-time data via Queue
  xTaskCreate(task_webserver_ap, "Task WebServer AP", 8192, NULL, 2, NULL);
  xTaskCreate( tiny_ml_task, "Tiny ML Task" ,2048  ,NULL  ,2 , NULL);
  Serial.println("TinyML task created");
  xTaskCreate(coreiot_task, "CoreIOT Task" ,4096  ,NULL  ,2 , NULL);
  // xTaskCreate(Task_Toogle_BOOT, "Task_Toogle_BOOT", 4096, NULL, 2, NULL);
}

void loop()
{
  // Loop is empty - all work is done in FreeRTOS tasks
  vTaskDelay(pdMS_TO_TICKS(1000));
}