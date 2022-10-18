#include <unistd.h>
#include "stdio.h"
#include "stdbool.h"
#include "web_host.h"

#define REQUEST_TIMEOUT_MS "10000"
#define ERROR_LOG_FILE "error.log"
#define PORT "8888,8884"

static bool _cancellation_token = false;

static void application(bool *_cancellation_token)
{
    // blocking the root thread from closing
    for (__uint8_t iteration_counter = 1; !*_cancellation_token; iteration_counter++)
    {
        fprintf(stdout, ".");
        bool ten_in_a_row = iteration_counter % 10 == 0;
        if (ten_in_a_row)
        {
            fprintf(stdout, "\n");
        }
        fflush(stdout);
        fflush(stderr);
        sleep(1);
    }
}

int main()
{
    return host_web_application((char *[]){
                                    "listening_ports",
                                    PORT,
                                    "request_timeout_ms",
                                    REQUEST_TIMEOUT_MS,
                                    "error_log_file",
                                    ERROR_LOG_FILE,
                                    0},
                                application, &_cancellation_token);
}