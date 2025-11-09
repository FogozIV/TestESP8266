#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESPAsyncTCP.h>
#include <ESP8266mDNS.h>

#define SERVER_HOST_NAME "test_esp_server"

#define TCP_PORT 80
#define DNS_PORT 53
#define SSID "Raspberry Eurobot"
#define PASSWORD "TestRaspberry"
std::shared_ptr<AsyncServer> server;
void setup() {
    Serial.begin(115200);
    delay(200);

    // Optional: set the STA hostname (DHCP host name)
    WiFi.hostname(SERVER_HOST_NAME);

    WiFi.begin(SSID, PASSWORD);             // Connect to the network
    Serial.print("Connecting to ");
    Serial.print(SSID); Serial.println(" ...");

    int i = 0;
    while (WiFi.status() != WL_CONNECTED) { // Wait for the Wi-Fi to connect
        delay(1000);
        Serial.print(++i); Serial.print(' ');
    }

    Serial.println('\n');
    Serial.println("Connection established!");
    Serial.print("IP address:\t");
    Serial.println(WiFi.localIP());

    // Start mDNS responder so the device is reachable as <SERVER_HOST_NAME>.local
    if (MDNS.begin(SERVER_HOST_NAME)) {
        MDNS.addService("http", "tcp", TCP_PORT);
        Serial.print("mDNS started: http://");
        Serial.print(SERVER_HOST_NAME);
        Serial.println(".local/");
    } else {
        Serial.println("Error setting up mDNS responder!");
    }

    server = std::make_shared<AsyncServer>(TCP_PORT);
    server->onClient([](void* parameters, AsyncClient* client) {
        Serial.println("Client connected");
        Serial.print("IP address:\t");
        Serial.println(client->remoteIP());
    }, nullptr);
    server->begin();
}

void loop() {
    // Keep mDNS responder running
    MDNS.update();
    // write your code here
}