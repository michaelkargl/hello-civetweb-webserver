#include "stdint.h"
#include "civetweb.h"
#include "stdbool.h"


/**
 * @brief Handles requests of any method against the /exit endpoint.
 * 
 * @param connection the request connection
 * @param web_host_cancellation_token a reference to the web host cancellation token. Setting it to true will cause the web host to stop listening for requests and close up shop.
 * @return http status code
 */
int exit_endpoint__handle(struct mg_connection *connection, bool *web_host_cancellation_token);