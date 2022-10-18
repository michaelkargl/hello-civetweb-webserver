#include "stdio.h"
#include "stdbool.h"
#include "web_host.h"

#define REQUEST_TIMEOUT_MS "10000"
#define ERROR_LOG_FILE "error.log"
#define PORT "8888,8884"

static bool _cancellation_token = false;

static int app_main(bool *_cancellation_token)
{
   printf("Running application...");
}

int main()
{
    return host_web_application((const char *[]){
                                    "listening_ports",
                                    PORT,
                                    "request_timeout_ms",
                                    REQUEST_TIMEOUT_MS,
                                    "error_log_file",
                                    ERROR_LOG_FILE,
                                    0},
                                app_main,
                                &_cancellation_token);
}