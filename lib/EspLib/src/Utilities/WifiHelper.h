#pragma once
#include <IPAddress.h>
#ifdef ESP8266
#include <ESP8266WiFi.h>
#elif defined(ESP32)
#include <WiFi.h>
#endif

const char* ssid = "Secret";
const char* password = "Secret";

// Static IP configuration
IPAddress local_IP(LOCAL_IP_OCTETS);     // Desired static IP
IPAddress gateway(192, 168, 2, 1);        // Your router's gateway
IPAddress subnet(255, 255, 255, 0);       // Subnet mask
IPAddress dns1(8, 8, 8, 8);               // Primary DNS (Google)
IPAddress dns2(8, 8, 4, 4);               // Secondary DNS (Google)

class WifiHelper {
public:
    static void begin() {
        // Configure static IP
        if (!WiFi.config(local_IP, gateway, subnet, dns1, dns2)) {
            Serial.println("STA Failed to configure");
        }

        // Connect to Wi-Fi
        WiFi.begin(ssid, password);
        Serial.print("Connecting to WiFi");

        while (WiFi.status() != WL_CONNECTED) {
            delay(500);
            Serial.print(".");
        }

        Serial.println("\nConnected to WiFi");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
    }
};