#include "unity.h"
#include "web_host.h"
#include "http_client.h"

#define STRINGIFY(var) #var
#define STRINGIFY_VALUE(var) STRINGIFY(var)

#define USE_HTTPS true
#define REQUEST_TIMEOUT_MS "10000"
#define ERROR_LOG_FILE "test-error.log"
#define PORT_HTTP 8888
#define PORT_HTTPS 8884
#define LOCALHOST "localhost"
#define STATUS_ENDPOINT "/status"
#define PORTS STRINGIFY_VALUE(PORT_HTTP) "," STRINGIFY_VALUE(PORT_HTTPS)

static http_status_code_t _get_application_status()
{
    const http_response_t response = http_client__get(
        !USE_HTTPS,
        LOCALHOST,
        PORT_HTTP,
        STATUS_ENDPOINT);
    
    http_status_code_t status_code = response.status_code;
    http_client__free(&response);
    return status_code;
}

static void _test_get_status__given_valid_request__returns_200OK() {
    http_status_code_t status_code = _get_application_status();
    TEST_ASSERT_EQUAL(HttpStatus_OK, status_code);
}


static int _run_tests(bool *cancellation_token) {
    UNITY_BEGIN();
    RUN_TEST(_test_get_status__given_valid_request__returns_200OK);
    
    web_host__stop();
    return UNITY_END();
}

int main() {
    bool cancellation_token = false;

    return web_host__start((const char *[]){
       "listening_ports",
       PORTS,
       "request_timeout_ms",
       REQUEST_TIMEOUT_MS,
       "error_log_file",
       ERROR_LOG_FILE,
       0
    }, _run_tests, &cancellation_token);
}

int app_main() {
    return main();
}