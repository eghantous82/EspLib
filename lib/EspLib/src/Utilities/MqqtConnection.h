#pragma once
#include <PubSubClient.h>

class MqqtConnection {
public:
    MqqtConnection(const char* clientId);

    void begin();
    void connect();
    void loop();
    void maintainConnection();
    void publish(const char* topic, const char* payload);
    void setClient(Client& client) {
        _client.setClient(client);
    }

private:
    char _statusTopic[64];
    char _stateTopic[64];
    const char* _clientId;
    PubSubClient _client;
};