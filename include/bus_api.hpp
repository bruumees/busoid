#pragma once

#include <WiFi.h>
#include <HTTPClient.h>

void connection_helper(char* identifier, char* password);
void init_connection();
void prim_request();