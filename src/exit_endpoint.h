#pragma once
#include "civetweb.h"


/**
 * @brief handles a /exit request
 * 
 * @param conn The connection from which the request has been made
 * @param cbdata A pointer holding additional request data (see endpoint registration for details)
 * @return int HTTP error code
 */
int exit_handler(struct mg_connection *conn, void *cbdata);