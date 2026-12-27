#include <Arduino.h>
#include <Wire.h>

// F1.8: temporary probe, once per pin assignment at startup.
static void scanI2c(uint8_t sda, uint8_t scl)
{
    pinMode(sda, INPUT);
    pinMode(scl, INPUT);
    delay(2);

    const int sdaLevel = digitalRead(sda);
    const int sclLevel = digitalRead(scl);
    Serial.printf("I2C: SDA GPIO%u=%s | SCL GPIO%u=%s\n",
                  sda, sdaLevel == HIGH ? "HIGH" : "LOW",
                  scl, sclLevel == HIGH ? "HIGH" : "LOW");

    if (sdaLevel != HIGH || sclLevel != HIGH)
    {
        Serial.println(F("Scan skipped: bus not idle."));
        return;
    }

    Wire.begin(sda, scl);
    Wire.setClock(100000);
    unsigned int responses = 0;

    // Skip reserved 7-bit addresses. Send only the address, no data.
    for (uint8_t address = 0x08; address <= 0x77; ++address)
    {
        Wire.beginTransmission(address);
        const uint8_t status = Wire.endTransmission();
        if (status == 0)
        {
            Serial.printf("ACK at 0x%02X\n", address);
            ++responses;
        }
        else if (status != 2) // Address NACK is expected for absent devices.
        {
            Serial.printf("Scan aborted at 0x%02X: Wire error %u\n", address, status);
            break;
        }
        yield();
    }

    pinMode(sda, INPUT);
    pinMode(scl, INPUT);
    Serial.printf("ACK count: %u\n", responses);
}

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

    scanI2c(4, 5);
    scanI2c(5, 4);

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
