#include "exit_controller.h"
#include "../base_controller.h"
#include "../../endpoints/exit/exit_endpoints.h"
#include "civetweb.h"
#include "stdbool.h"

#define EXIT_PATH "/exit"

static int _handle_request(struct mg_connection *connection, void *data)
{
    printf("[ExitHandler]: Handling request.\n");
    bool *cancellation_token = (bool *)data;
    
    int status = exit_endpoint__handle(connection, cancellation_token);

    return status;
}

void exit_controller__register(
    struct mg_context *webserver_context,
    bool *cancellation_token)
{
    mg_set_request_handler(
        webserver_context,
        EXIT_PATH,
        _handle_request,
        cancellation_token);
}