#pragma once
#include "stdbool.h"
#include "civetweb.h"
#include "../base_controller.h"

/**
 * @brief registers all endpoints of the order controller
 *
 * @param webserver_context The webserver that is hosting the endpoints
 * @param cancellation_token A reference to a boolean that signalizes a request for cancellation.
 */
void order_controller__register(
    struct mg_context *webserver_context,
    bool *cancellation_token);