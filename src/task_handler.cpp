#include <task_handler.h>

void handleWebSocketMessage(String message)
{
    Serial.println(message);
    StaticJsonDocument<256> doc;

    DeserializationError error = deserializeJson(doc, message);
    if (error)
    {
        Serial.println("❌ Lỗi parse JSON!");
        return;
    }
    JsonObject value = doc["value"];
    if (doc["page"] == "device")
    {
        if (!value.containsKey("gpio") || !value.containsKey("status"))
        {
            Serial.println("⚠️ JSON thiếu thông tin gpio hoặc status");
            return;
        }

        int gpio = value["gpio"];
        String status = value["status"].as<String>();

        Serial.printf("⚙️ Điều khiển GPIO %d → %s\n", gpio, status.c_str());

        if (gpio == 45) {
            // Control NeoPixel enabled flag
            if (status.equalsIgnoreCase("ON")) {
                neoPixelOn = true;
                Serial.printf("🔴 NeoPixel enabled\n");
            } else if (status.equalsIgnoreCase("OFF")) {
                neoPixelOn = false;
                Serial.printf("⚫ NeoPixel disabled\n");
            }
        } else if (gpio == 48) {
            // Control LED enabled flag
            if (status.equalsIgnoreCase("ON")) {
                ledOn = true;
                Serial.printf("🔆 LED enabled\n");
            } else if (status.equalsIgnoreCase("OFF")) {
                ledOn = false;
                Serial.printf("💤 LED disabled\n");
            }
        } else {
            // Control regular GPIO
            pinMode(gpio, OUTPUT);
            if (status.equalsIgnoreCase("ON"))
            {
                digitalWrite(gpio, HIGH);
                Serial.printf("🔆 GPIO %d ON\n", gpio);
            }
            else if (status.equalsIgnoreCase("OFF"))
            {
                digitalWrite(gpio, LOW);
                Serial.printf("💤 GPIO %d OFF\n", gpio);
            }
        }

        // Send feedback to all WebSocket clients
        String feedbackMsg = "{\"page\":\"device_feedback\",\"value\":{\"gpio\":" + String(gpio) + ",\"status\":\"" + status + "\"}}";
        ws.textAll(feedbackMsg);
    }
    else if (doc["page"] == "setting")
    {
        String WIFI_SSID = doc["value"]["ssid"].as<String>();
        String WIFI_PASS = doc["value"]["password"].as<String>();
        String CORE_IOT_TOKEN = doc["value"]["token"].as<String>();
        String CORE_IOT_SERVER = doc["value"]["server"].as<String>();
        String CORE_IOT_PORT = doc["value"]["port"].as<String>();

        Serial.println("📥 Nhận cấu hình từ WebSocket:");
        Serial.println("SSID: " + WIFI_SSID);
        Serial.println("PASS: " + WIFI_PASS);
        Serial.println("TOKEN: " + CORE_IOT_TOKEN);
        Serial.println("SERVER: " + CORE_IOT_SERVER);
        Serial.println("PORT: " + CORE_IOT_PORT);

        // 👉 Gọi hàm lưu cấu hình
        Save_info_File(WIFI_SSID, WIFI_PASS, CORE_IOT_TOKEN, CORE_IOT_SERVER, CORE_IOT_PORT);

        // Phản hồi lại client (tùy chọn)
        String msg = "{\"status\":\"ok\",\"page\":\"setting_saved\"}";
        ws.textAll(msg);
    }
}
