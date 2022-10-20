#pragma once
#include "civetweb.h"
#include "stdbool.h"

/**
 * @brief registers all endpoints of the exit_controller
 *
 * @param webserver_context The webserver that is hosting the endpoints
 * @param cancellation_token A reference to a boolean that signalizes a request for cancellation.
 */
void exit_controller__register(
    struct mg_context *webserver_context,
    bool *cancellation_token);