#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <WiFiManager.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

void printToLCD(String msg);
void successBeep();
void failureBeep();

#define BUZZER_PIN D8
LiquidCrystal_I2C lcd(0x27, 16, 2);

String serverURL = "https://example.com"; // your server URL here

void setup()
{
    pinMode(LED_BUILTIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    Serial.begin(115200);

    lcd.init();
    lcd.backlight();
    printToLCD("Connecting to WiFi...");

    connectToWifi();
}

void loop()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        connectToWifi();
    }
    else
    {
        WiFiClientSecure client;
        client.setInsecure();
        HTTPClient http;
        http.begin(client, serverURL);

        successBeep();
        printToLCD("Sending Request...");

        int httpCode = http.GET();

        if (httpCode > 0)
        {
            printToLCD("Server Pinged Successfully");
            successBeep();
        }
        else
        {
            printToLCD("Unable to Ping Server");
            failureBeep();
        }

        http.end();

        delay(3000);
        printToLCD("Waiting...");
        delay(600000); // Wait 10 minutes before next request
        // Use ESP.deepSleep(10 * 60 * 1000000); for deep sleep, but ensure GPIO16 (D0) is connected to RESET pin
    }
}

void printToLCD(String msg)
{
    int row = 0;
    int col = 0;

    lcd.clear();

    for (unsigned int i = 0; i < msg.length(); i++)
    {
        if (col == 16 || msg[i] == '\n')
        {
            row++;
            col = 0;

            if (msg[i] == '\n')
                continue;
        }

        lcd.setCursor(col++, row);
        lcd.print(msg[i]);
    }
}

void connectToWifi()
{
    WiFiManager wifiManager;

    // the following will reset saved credentials
    // wifiManager.resetSettings();

    // the following will try saved Wi-Fi, if not found, it starts AP "ESP Setup"
    if (!wifiManager.autoConnect("ESP Setup"))
    {
        printToLCD("Can't Connect to WiFi");
        failureBeep();
        return;
    }

    successBeep();
    printToLCD("Connected");

    delay(2000);
}

void successBeep()
{
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);

    digitalWrite(BUZZER_PIN, LOW);
}

void failureBeep()
{
    digitalWrite(BUZZER_PIN, HIGH);
    delay(1000);

    digitalWrite(BUZZER_PIN, LOW);
}
