#include <WiFi.h>
#include <HTTPClient.h>

const char* PRIM_URL = "https://prim.iledefrance-mobilites.fr/marketplace/stop-monitoring";

const char* MONITORING_REF_VICSARD_1 = "STIF:StopPoint:Q:7904:";
const char* MONITORING_REF_VICSARD_2 = "STIF:StopPoint:Q:39358:";

unsigned long lastTime = 0;
unsigned long timerDelay = 5000;

void connection_helper(char* identifier, char* password);
void init_connection();