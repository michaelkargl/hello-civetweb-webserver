#include "exit_endpoints.h"
#include "stdio.h"

int exit_endpoint__handle(struct mg_connection *connection, bool *cancellation_token)
{
    printf("[ExitHandler]: Handling request.\n");
    printf("[ExitHandler]: Requesting cancellation.\n");
    *cancellation_token = true;
    
    return 0;
}