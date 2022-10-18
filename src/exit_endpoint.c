#include "exit_endpoint.h"
#include "stdbool.h"

int exit_handler(struct mg_connection *conn, void *cbdata)
{
    bool *cancellation_token = (bool *)cbdata;

    printf("[ExitHandler]: Handling request.\n");
    *cancellation_token = true;
    return 0;
}
