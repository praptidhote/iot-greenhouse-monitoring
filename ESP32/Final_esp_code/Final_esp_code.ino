#include <WiFi.h>
#include <ThingSpeak.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

unsigned long channelID = 3433926;
const char* writeAPIKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

WiFiClient client;

HardwareSerial STMSerial(2);   // UART2

String rxString = "";

void setup()
{
    Serial.begin(115200);

    // UART2
    // RX = GPIO16
    // TX = GPIO17
    STMSerial.begin(115200, SERIAL_8N1, 16, 17);

    Serial.print("Connecting to WiFi");

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi Connected");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    ThingSpeak.begin(client);

    Serial.println("Waiting for STM32 Data...");
}

void loop()
{
    while (STMSerial.available())
    {
        char c = STMSerial.read();

        if (c == '\n')
        {
            rxString.trim();

            Serial.print("Received: ");
            Serial.println(rxString);

            long ldrValue = 0;
            long moistureValue = 0;

            // Expected format:
            // LDR=2,Moist=3733
            if (sscanf(rxString.c_str(),
                       "LDR=%ld,Moist=%ld",
                       &ldrValue,
                       &moistureValue) == 2)
            {
                Serial.print("LDR = ");
                Serial.println(ldrValue);

                Serial.print("Soil Moisture = ");
                Serial.println(moistureValue);

                ThingSpeak.setField(1, (int)ldrValue);
                ThingSpeak.setField(2, (int)moistureValue);

                int response = ThingSpeak.writeFields(channelID, writeAPIKey);

                if (response == 200)
                {
                    Serial.println("ThingSpeak Upload Successful");
                }
                else
                {
                    Serial.print("ThingSpeak Error : ");
                    Serial.println(response);
                }

                // ThingSpeak Free account requires >15 sec delay
                delay(16000);
            }
            else
            {
                Serial.println("Parsing Failed!");
            }

            rxString = "";
        }
        else if (c != '\r')
        {
            rxString += c;
        }
    }

    // Reconnect WiFi if disconnected
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi Lost! Reconnecting...");

        WiFi.disconnect();
        WiFi.begin(ssid, password);

        while (WiFi.status() != WL_CONNECTED)
        {
            delay(500);
            Serial.print(".");
        }

        Serial.println("\nWiFi Reconnected");
    }
}
