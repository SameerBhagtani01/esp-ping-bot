# 🚀 ESP8266 Ping Bot with WiFiManager & LCD Display 📟

A simple and reliable ESP8266-based ping bot that keeps tabs on your server! It sends HTTPS requests every 10 minutes, shows the status on a cool 16x2 I2C LCD, and beeps to let you know how things are going. Plus, it’s super easy to configure with WiFiManager’s setup portal! 🎉

## ✨ Features

-   🔄 **Auto-connect & fallback:** Connects to saved Wi-Fi or starts AP mode (`ESP Setup`) if disconnected
-   🌐 **HTTPS Ping:** Sends periodic GET requests to your server endpoint
-   🖥️ **Visual feedback:** Displays connection & request status on a 16x2 I2C LCD
-   🔊 **Audible alerts:** Success and failure indicated by distinct buzzer beeps
-   🛠️ **User-friendly:** Perfect for network monitoring or IoT projects

## 🧰 Hardware Needed

-   ESP8266 dev board (e.g., NodeMCU, Wemos D1 Mini) 🛠️
-   I2C 16x2 LCD (address `0x27`) 📟
-   Buzzer connected to GPIO D8 🔔
-   (Optional) Connect GPIO16 (D0) to RESET for deep sleep wake-up 💤

## 📦 Dependencies

-   ESP8266WiFi
-   ESP8266HTTPClient
-   WiFiClientSecureBearSSL
-   WiFiManager
-   LiquidCrystal_I2C
-   Wire

## 🎯 How to Use

1. Change the variable `serverURL` in `main.cpp` to the server's URL you want to ping.
2. Flash the code onto your ESP8266.
3. On first boot or if Wi-Fi drops, connect to the AP named `ESP Setup` and configure your Wi-Fi credentials.
4. Once connected, the bot pings your server every 10 mins, showing status on the LCD and beeping for success/failure.
5. Lost connection? The device falls back to AP setup mode to get you back online quickly! 🔄

## ⚠️ Things to Note

-   HTTPS client is insecure by default for easy prototyping — consider adding cert validation for production 🔒
-   Deep sleep mode requires a hardware jumper between GPIO16 and RESET pins 💤
-   Messages longer than 32 chars on LCD get truncated — keep it short & sweet! 😉
