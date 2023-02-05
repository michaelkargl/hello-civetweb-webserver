#include "order_service.h"
#include "http_client.h"

void order_service__place()
{
    // demo json request (this would be constructed usin cJSON)
    const char order_json[] = "{"
                              "\"data\": {"
                              "\"id\":535,"
                              "\"Product\":\"Thing 111\","
                              "\"Price\":633050295"
                              "}"
                              "}";

    const http_response_t response = http_client__post(
        false,
        "localhost",
        8888,
        "/order",
        "text/json",
        order_json,
        sizeof(order_json));
    
    http_client__free(&response);
}