#include "exit_endpoint.h"
#include "stdbool.h"

int exit_handler(struct mg_connection *conn, void *cbdata)
{
    printf("[ExitHandler]: Handling request.\n");
    bool *cancellation_token = (bool *)cbdata;

    *cancellation_token = true;
    return 0;
}
