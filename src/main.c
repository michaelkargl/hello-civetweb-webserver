#include "stdio.h"
#include "stdbool.h"
#include "web_host.h"

#define REQUEST_TIMEOUT_MS "10000"
#define ERROR_LOG_FILE "error.log"
#define PORTS "8888,8884"

static bool _cancellation_token = false;

static void app_main(bool *_cancellation_token)
{
    printf("\n");
    printf("-------------------------------------------------\n");
    printf("Running webserver on: http://localhost: " PORTS"\n");
    printf("-------------------------------------------------\n");
    printf("\n");
}

int main()
{
    return host_web_application((const char *[]){
                                    "listening_ports",
                                    PORTS,
                                    "request_timeout_ms",
                                    REQUEST_TIMEOUT_MS,
                                    "error_log_file",
                                    ERROR_LOG_FILE,
                                    0},
                                app_main, &_cancellation_token);
}