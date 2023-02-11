#include "web_host.h"
#include "civetweb.h"
#include "stdio.h"
#include "controllers/status/status_controller.h"
#include "controllers/exit/exit_controller.h"
#include "controllers/order/order_controller.h"
#include "string.h"
#include <unistd.h>

#define LOGGING_DISABLED 1
#define LOGGING_ENABLED 0
#define CANCELATION_MONITORING_INTERVAL_IN_SECONDS 1
#define CANCELATION_MONITORING_PROGRESS_OUTPUT true

static struct mg_callbacks _event_callbacks;
static struct mg_context *_webserver_context = NULL;

static int _log_message(const struct mg_connection *conn, const char *message)
{
    printf("[_log_message]: %s\n", message);
    return LOGGING_ENABLED;
}

static void _register_event_callbacks()
{
    printf("registering event callbacks...\n");
    memset(&_event_callbacks, 0, sizeof(_event_callbacks));
    _event_callbacks.log_message = _log_message;
    _event_callbacks.log_access = _log_message;
}

static void _initialize_webserver()
{
    printf("initializing webserver...\n");
    mg_init_library(MG_FEATURES_DEFAULT);
    _register_event_callbacks();
}

/**
 * @brief Registers endpoints to the live web server
 * @param cancellation_token a token that, if set to true, will signal cancellation to its owner
 */
static void _register_endpoints(bool *cancellation_token)
{
    printf("initializing request handlers...\n");
    exit_controller__register(_webserver_context, cancellation_token);
    status_controller__register(_webserver_context, cancellation_token);
    order_controller__register(_webserver_context, cancellation_token);
}

static void _stop_webserver()
{
    printf("stopping web server...\n");
    if (_webserver_context == NULL)
    {
        return;
    }

    mg_stop(_webserver_context);
    printf("Server stopped.\n");
    printf("Bye!\n");
}

static bool _start_webserver(const char *webserver_options[])
{
    printf("Starting web server...\n");
    _webserver_context = mg_start(&_event_callbacks, NULL, webserver_options);
    return _webserver_context != NULL;
}

static void _await_cancellation(bool *cancellation_token)
{
    printf("Awaiting cancellation...\n");
    
    // blocking the root thread from closing
    for (__uint8_t iteration_counter = 1; !*cancellation_token; iteration_counter++)
    {
#if (CANCELATION_MONITORING_PROGRESS_OUTPUT)
        fprintf(stdout, *cancellation_token ? "x" : "o");
        bool ten_in_a_row = iteration_counter % 10 == 0;
        if (ten_in_a_row)
        {
            fprintf(stdout, "\n");
            iteration_counter = 1;
        }
        fflush(stdout);
        fflush(stderr);
#endif
        sleep(CANCELATION_MONITORING_INTERVAL_IN_SECONDS);
    }

    printf("Cancelation requested...\n");
}

int host_web_application(
    const char *webserver_options[],
    void (*application_fn)(bool *),
    bool *cancellation_token)
{
    printf("starting host...\n");

    _initialize_webserver();
    if (!_start_webserver(webserver_options))
    {
        fprintf(stderr, "Unable to start web server instance...\n");
        return 1;
    }

    _register_endpoints(cancellation_token);
    // TODO: capture and return status code
    application_fn(cancellation_token);
    _await_cancellation(cancellation_token);
    _stop_webserver();

    return 0;
}