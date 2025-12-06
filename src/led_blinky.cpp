#include "led_blinky.h"
#include <cmath>

// LED blinks based on temperature changes: stable=ON, rising=fast, falling=slow

void led_blinky(void *pvParameters){
  pinMode(LED_GPIO, OUTPUT);

  float lastTemperature = 0.0f;
  float currentTemperature = 0.0f;
  enum BlinkState { STATE_ON, STATE_BLINK_FAST, STATE_BLINK_SLOW } state = STATE_ON;
  const float EPSILON = 0.01f;

  while(1) {
    if (!ledOn) {
      digitalWrite(LED_GPIO, LOW);
      vTaskDelay(pdMS_TO_TICKS(200));
      continue;
    }

    // Receive temperature via Queue
    if (xQueueToLED != NULL) {
      if (xQueueReceive(xQueueToLED, &currentTemperature, 0) == pdTRUE) {
        if (fabs(currentTemperature - lastTemperature) <= EPSILON) {
          state = STATE_ON;
        } else if (currentTemperature > lastTemperature) {
          state = STATE_BLINK_FAST;
        } else {
          state = STATE_BLINK_SLOW;
        }
        lastTemperature = currentTemperature;
      }
    }

    switch(state) {
      case STATE_ON:
        digitalWrite(LED_GPIO, HIGH);
        vTaskDelay(pdMS_TO_TICKS(200));
        break;
      case STATE_BLINK_FAST:
        digitalWrite(LED_GPIO, HIGH);
        vTaskDelay(pdMS_TO_TICKS(100));
        digitalWrite(LED_GPIO, LOW);
        vTaskDelay(pdMS_TO_TICKS(100));
        break;
      case STATE_BLINK_SLOW:
        digitalWrite(LED_GPIO, HIGH);
        vTaskDelay(pdMS_TO_TICKS(500));
        digitalWrite(LED_GPIO, LOW);
        vTaskDelay(pdMS_TO_TICKS(500));
        break;
    }
  }
}