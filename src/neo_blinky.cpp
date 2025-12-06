#include "neo_blinky.h"
#include "global.h"
#include <cmath>

// NeoPixel color based on humidity: <57% blue, 57-67% green, >67% red
// Blink pattern: stable=solid, rising=fast, falling=slow

void neo_blinky(void *pvParameters){

    Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
    strip.begin();
    strip.clear();
    strip.show();

    float lastHumidity = 0.0f;
    float currentHumidity = 0.0f;
    enum BlinkState { STATE_SOLID, STATE_BLINK_FAST, STATE_BLINK_SLOW } state = STATE_SOLID;
    const float EPSILON = 0.3f;
    uint8_t color[3] = {0, 0, 0};
    
    while(1) {
        if (!neoPixelOn) {
            strip.setPixelColor(0, strip.Color(0, 0, 0));
            strip.show();
            vTaskDelay(pdMS_TO_TICKS(200));
            continue;
        }

        // Receive humidity via Queue
        if (xQueueToNeo != NULL) {
            if (xQueueReceive(xQueueToNeo, &currentHumidity, 0) == pdTRUE) {
                if (fabs(currentHumidity - lastHumidity) <= EPSILON) {
                    state = STATE_SOLID;
                } else if (currentHumidity > lastHumidity) {
                    state = STATE_BLINK_FAST;
                } else {
                    state = STATE_BLINK_SLOW;
                }
                
                // Set color based on humidity level
                if (currentHumidity < 57) {
                    color[0] = 0;   color[1] = 0;   color[2] = 255;  // Blue
                } else if (currentHumidity < 67) {
                    color[0] = 0;   color[1] = 255; color[2] = 0;    // Green
                } else {
                    color[0] = 255; color[1] = 0;   color[2] = 0;    // Red
                }
                lastHumidity = currentHumidity;
            }
        }

        switch(state) {
            case STATE_SOLID:
                strip.setPixelColor(0, strip.Color(color[0], color[1], color[2]));
                strip.show();
                vTaskDelay(pdMS_TO_TICKS(200));
                break;
            case STATE_BLINK_FAST:
                strip.setPixelColor(0, strip.Color(color[0], color[1], color[2]));
                strip.show();
                vTaskDelay(pdMS_TO_TICKS(100));
                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();
                vTaskDelay(pdMS_TO_TICKS(100));
                break;
            case STATE_BLINK_SLOW:
                strip.setPixelColor(0, strip.Color(color[0], color[1], color[2]));
                strip.show();
                vTaskDelay(pdMS_TO_TICKS(500));
                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();
                vTaskDelay(pdMS_TO_TICKS(500));
                break;
        }
    }
}