#include <Arduino.h>
#include <PubSubClient.h>
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#elif defined(ESP32)
#include <WiFi.h>
#endif
#include "MqqtConnection.h"

#define MQTT_SERVER "your_mqtt_server_address" // Replace with your MQTT server address
#define MQTT_PORT 1883 // Replace with your MQTT server port
#define MQTT_USERNAME "your_mqtt_username" // Replace with your MQTT username
#define MQTT_PASSWORD "your_mqtt_password" // Replace with your MQTT password

MqqtConnection::MqqtConnection(const char* clientId)
    : _clientId(clientId)
{
    snprintf(_statusTopic, sizeof(_statusTopic), "%s/status", _clientId);
    snprintf(_stateTopic, sizeof(_stateTopic), "%s/state", _clientId);
    _client.setServer(MQTT_SERVER, MQTT_PORT);
}

void MqqtConnection::begin() {
    //_client.set_Callback(callback);
}

void MqqtConnection::connect() {
    while (!_client.connected()) {
        Serial.print("Connecting to MQTT...");
        if (_client.connect(_clientId, MQTT_USERNAME, MQTT_PASSWORD)) {
            Serial.println("connected");
        } else {
            Serial.print("failed, rc=");
            Serial.print(_client.state());
            Serial.println(" try again in 5 seconds");
            delay(5000);
        }
    }
}

void MqqtConnection::loop() {
    if (!_client.connected()) {
        connect();
    }
    _client.loop();
}

void MqqtConnection::maintainConnection() {
    while (!_client.connected()) {
        Serial.print("Connecting to MQTT broker...");
        bool connected = _client.connect(
            _clientId,
            MQTT_USERNAME,
            MQTT_PASSWORD,
            _statusTopic, // Last Will and Testament (LWT) topic
            0,
            true,
            "offline");

        if (connected) {
            Serial.println("connected");
            _client.publish(_statusTopic, "online", true);
            _client.subscribe(/*TOPIC_COMMAND*/"sdf");
        } 
        else{
            Serial.print("failed, rc=");
            Serial.print(_client.state());
            Serial.println(" — retrying in 3s");
            delay(3000);
        }
    }
}


void MqqtConnection::publish(const char* topic, const char* payload) {
    _client.publish(topic, payload);
}

