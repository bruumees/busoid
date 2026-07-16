#include "bus_api.hpp"
#include "credentials.hpp"

const char* PRIM_URL = "https://prim.iledefrance-mobilites.fr/marketplace/stop-monitoring";

const char* MONITORING_REF_VICSARD_1 = "STIF:StopPoint:Q:7904:";
const char* MONITORING_REF_VICSARD_2 = "STIF:StopPoint:Q:39358:";

const char* PRIM_ROOT_CA = R"EOF(
-----BEGIN CERTIFICATE-----
MIICCTCCAY6gAwIBAgINAgPlwGjvYxqccpBQUjAKBggqhkjOPQQDAzBHMQswCQYD
VQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2VzIExMQzEUMBIG
A1UEAxMLR1RTIFJvb3QgUjQwHhcNMTYwNjIyMDAwMDAwWhcNMzYwNjIyMDAwMDAw
WjBHMQswCQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2Vz
IExMQzEUMBIGA1UEAxMLR1RTIFJvb3QgUjQwdjAQBgcqhkjOPQIBBgUrgQQAIgNi
AATzdHOnaItgrkO4NcWBMHtLSZ37wWHO5t5GvWvVYRg1rkDdc/eJkTBa6zzuhXyi
QHY7qca4R9gq55KRanPpsXI5nymfopjTX15YhmUPoYRlBtHci8nHc8iMai/lxKvR
HYqjQjBAMA4GA1UdDwEB/wQEAwIBhjAPBgNVHRMBAf8EBTADAQH/MB0GA1UdDgQW
BBSATNbrdP9JNqPV2Py1PsVq8JQdjDAKBggqhkjOPQQDAwNpADBmAjEA6ED/g94D
9J+uHXqnLrmvT/aDHQ4thQEd0dlq7A/Cr8deVl5c1RxYIigL9zC2L7F8AjEA8GE8
p/SgguMh1YQdc4acLa/KNJvxn7kjNuK8YAOdgLOaVsjh4rsUecrNIdSUtUlD
-----END CERTIFICATE-----
)EOF";

unsigned long lastTime = 0;
unsigned long timerDelay = 5000;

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
    if(WiFi.status() != WL_CONNECTED){
        Serial.println("Error : You are not connected.");
    }
    else{
        WiFiClientSecure client;
        client.setCACert(PRIM_ROOT_CA);

        HTTPClient http;

        String url = String(PRIM_URL) + "?MonitoringRef=" + MONITORING_REF_VICSARD_1;
        
        http.begin(client, url);
        http.addHeader("api_key", API_KEY);
        int code = http.GET();
        
        Serial.print(code);
        /*
        http.begin(client, "https://api.github.com");
        int code = http.GET();
        Serial.println(code);
        */

    }
}