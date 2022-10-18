#pragma once
#include "stdbool.h"
#include "civetweb.h"


/**
 * @brief Handles a /status web request
 * 
 * @param conn The connection from which the request has been made
 * @param cbdata A pointer holding additional request data (see endpoint registration for details)
 * @return int HTTP error code
 */
int status_handler(struct mg_connection *conn, void *cbdata);