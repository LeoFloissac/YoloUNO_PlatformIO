#include "task_webserver.h"
#include <WiFi.h>

// Access Point credentials
#define AP_SSID "YoloUNO_AP"
#define AP_PASS "12345678"

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

bool webserver_isrunning = false;

// Send data to all connected WebSocket clients
void Webserver_sendata(String data)
{
    if (ws.count() > 0)
    {
        ws.textAll(data);
        Serial.println("📤 Data sent via WebSocket: " + data);
    }
}

void onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len)
{
    if (type == WS_EVT_CONNECT)
    {
        Serial.printf("WebSocket client #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
    }
    else if (type == WS_EVT_DISCONNECT)
    {
        Serial.printf("WebSocket client #%u disconnected\n", client->id());
    }
    else if (type == WS_EVT_DATA)
    {
        AwsFrameInfo *info = (AwsFrameInfo *)arg;

        if (info->opcode == WS_TEXT)
        {
            String message;
            message += String((char *)data).substring(0, len);
            handleWebSocketMessage(message);
        }
    }
}

void connnectWSV()
{
    ws.onEvent(onEvent);
    server.addHandler(&ws);
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(LittleFS, "/index.html", "text/html"); });
    server.on("/script.js", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(LittleFS, "/script.js", "application/javascript"); });
    server.on("/styles.css", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(LittleFS, "/styles.css", "text/css"); });
    server.on("/raphael.min.js", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(LittleFS, "/raphael.min.js", "application/javascript"); });
    server.on("/justgage.min.js", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(LittleFS, "/justgage.min.js", "application/javascript"); });
    server.on("/fontawesome.min.css", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(LittleFS, "/fontawesome.min.css", "text/css"); });
    server.begin();
    ElegantOTA.begin(&server);
    webserver_isrunning = true;
}

void Webserver_stop()
{
    ws.closeAll();
    server.end();
    webserver_isrunning = false;
}

void Webserver_reconnect()
{
    if (!webserver_isrunning)
    {
        connnectWSV();
    }
    ElegantOTA.loop();
}

// Task 4: WebServer in Access Point mode with real-time sensor data
void task_webserver_ap(void *pvParameters)
{
    // Initialize LittleFS for serving web files
    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS mount failed!");
        vTaskDelete(NULL);
        return;
    }
    Serial.println("LittleFS mounted successfully");

    // Start WiFi in Access Point mode
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS);
    Serial.println("Access Point started");
    Serial.print("AP IP address: ");
    Serial.println(WiFi.softAPIP());

    // Start WebServer
    connnectWSV();
    Serial.println("WebServer started on port 80");

    SensorData_t sensorData;

    while (1)
    {
        // Receive sensor data via Queue
        if (xQueueToWebServer != NULL && xQueueReceive(xQueueToWebServer, &sensorData, 0) == pdTRUE)
        {
            // Build JSON and send to clients
            StaticJsonDocument<128> doc;
            doc["temperature"] = sensorData.temperature;
            doc["humidity"] = sensorData.humidity;
            
            String jsonString;
            serializeJson(doc, jsonString);
            Webserver_sendata(jsonString);
        }

        // Handle OTA updates
        ElegantOTA.loop();

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

//192.168.4.1