#include "temp_humi_monitor.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

DHT20 dht20;

void temp_humi_monitor(void *pvParameters){

    Wire.begin(11, 12);
    Serial.begin(115200);
    dht20.begin();

    SensorData_t sensorData;

    while (1){
        
        dht20.read();
        float temperature = dht20.getTemperature();
        float humidity = dht20.getHumidity();

        if (isnan(temperature) || isnan(humidity)) {
            Serial.println("Failed to read from DHT sensor!");
            temperature = humidity = -1;
        }

        sensorData.temperature = temperature;
        sensorData.humidity = humidity;

        // Send data via Queues
        if (xQueueToLED != NULL) {
            xQueueOverwrite(xQueueToLED, &sensorData.temperature);
        }
        if (xQueueToNeo != NULL) {
            xQueueOverwrite(xQueueToNeo, &sensorData.humidity);
        }
        if (xQueueToLCD != NULL) {
            xQueueOverwrite(xQueueToLCD, &sensorData);
        }
        if (xQueueToWebServer != NULL) {
            xQueueOverwrite(xQueueToWebServer, &sensorData);
        }
        if (xQueueToTinyML != NULL) {
            xQueueOverwrite(xQueueToTinyML, &sensorData);
        }

        Serial.print("Humidity: ");
        Serial.print(humidity);
        Serial.print("%  Temperature: ");
        Serial.print(temperature);
        Serial.println("°C");
        
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}