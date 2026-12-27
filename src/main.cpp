#include <Arduino.h>

void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("==============================");
    Serial.println("LIN Bus Diag");
    Serial.println("Hardware validation - F1");
    Serial.println("==============================");

    Serial.printf("Chip ID: 0x%06X\n", ESP.getChipId());
    Serial.printf("CPU: %u MHz\n", ESP.getCpuFreqMHz());
    Serial.printf("Flash real: %u bytes\n", ESP.getFlashChipRealSize());
    Serial.printf("Flash config: %u bytes\n", ESP.getFlashChipSize());
    Serial.printf("Free heap: %u bytes\n", ESP.getFreeHeap());

    Serial.println("System initialized.");
}

void loop()
{
    static uint32_t previousMillis = 0;

    if (millis() - previousMillis >= 1000)
    {
        previousMillis = millis();

        Serial.printf(
            "Uptime: %lu s | Free heap: %u bytes\n",
            millis() / 1000UL,
            ESP.getFreeHeap()
        );
    }
}
