#include "lcd_display.h"

LiquidCrystal_I2C lcd(33, 16, 2);

void lcd_display(void *pvParameters)
{
    lcd.begin();
    lcd.backlight();

    SensorData_t sensorData;
    sensorData.temperature = 0;
    sensorData.humidity = 0;

    while (1)
    {
        // Receive sensor data via Queue
        if (xQueueToLCD != NULL) {
            if (xQueueReceive(xQueueToLCD, &sensorData, 0) == pdTRUE) {
                float temp = sensorData.temperature;
                float humi = sensorData.humidity;

                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Temp: ");
                lcd.print(temp, 1);
                lcd.print("C");

                lcd.setCursor(0, 1);
                lcd.print("Humi: ");
                lcd.print(humi, 1);

                // Display state: NORMAL / WARNING / CRITICAL
                if (temp < 30 && humi < 60) {
                    lcd.print("%  OK");
                    Serial.println("[LCD] NORMAL state displayed");
                }
                else if ((temp > 30 && humi < 60) || (temp < 30 && humi > 60)) {
                    lcd.print("% WARN");
                    Serial.println("[LCD] WARNING state displayed");
                }
                else {
                    lcd.print("% CRIT");
                    Serial.println("[LCD] CRITICAL state displayed");
                }
            }
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}