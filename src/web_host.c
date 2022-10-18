#include "web_host.h"
#include "civetweb.h"
#include "stdio.h"
#include "status_endpoint.h"
#include "exit_endpoint.h"
#include "string.h"

#define STATUS_URI "/status"
#define EXIT_URI "/exit"

static struct mg_callbacks _event_callbacks;
static struct mg_context *_webserver_context = NULL;

static int _log_message(const struct mg_connection *conn, const char *message)
{
    printf("[log_message]: %s", message);
    return 1;
}

static void _initialize_webserver()
{
    mg_init_library(0);

    memset(&_event_callbacks, 0, sizeof(_event_callbacks));
    _event_callbacks.log_message = _log_message;
}

static void _register_endpoints(bool *cancellation_token)
{
    fprintf(stdout, "initializing request handlers...\n");
    mg_set_request_handler(_webserver_context, STATUS_URI, status_handler, cancellation_token);
    mg_set_request_handler(_webserver_context, EXIT_URI, exit_handler, cancellation_token);
}

static void _stop_webserver(struct mg_context *webserver_context)
{
    if (_webserver_context == NULL)
    {
        return;
    }

    mg_stop(&_webserver_context);
    fprintf(stdout, "Server stopped.\n");
    fprintf(stdout, "Bye!\n");
}

int host_web_application(
    const char *webserver_options[],
    void (*application_fn)(bool *),
    bool *cancellation_token)
{
    _initialize_webserver();

    fprintf(stdout, "Starting web server...\n");
    _webserver_context = mg_start(&_event_callbacks, NULL, webserver_options);

    _register_endpoints(cancellation_token);
    application_fn(cancellation_token);

    _stop_webserver();
    return 0;
}