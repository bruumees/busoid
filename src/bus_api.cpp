#include "bus_api.hpp"
#include "credentials.hpp"

void connection_helper(const char* identifier, const char* password){
    WiFi.begin(identifier, password);
    Serial.println("Connecting to " + String(identifier));
    while(WiFi.status() != WL_CONNECTED){
        Serial.print(".");
        delay(500);
    }

    Serial.println("\nConnected to " + String(identifier));
    Serial.print("Local ESP32 IP :");
    Serial.println(WiFi.localIP());
}

void init_connection(){
    connection_helper(ssid, pswd);
}

void prim_request(){
    
}