#include "application_health_service.h"
#include "http_client.h"
#include "stdio.h"
#include "stdlib.h"

bool application_health_service__get_health_state()
{
    printf("Testing for application health...\n");
    const bool use_ssl = false;
    const http_response_t response = http_client__invoke_web_request("GET", use_ssl, "127.0.0.1", 8888, "/status");

    bool endpoint_responded = response.status_code == HttpStatus_OK && response.payload != NULL && response.payload_length > 0;
    if (!endpoint_responded)
    {
        printf("Endpoint was unresponsive. Assuming unhealthy state!\n");
        return false;
    }

    printf("Received response: %s.\n", response.payload);
    http_client__free(&response);
    return true;
}