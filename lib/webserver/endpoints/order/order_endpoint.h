#include "civetweb.h"
#include "http_status_codes.h"
#include "cJSON.h"
#include "stdbool.h"


/**
 * @brief handles /order requests of any method
 * 
 * @param connection a request connection
 * @param order_event_message a reference to an order payload JSON document
 * @param cancellation_token use this token in long running tasks to see if cancellation was requested.
 * @return http_status_code_t
 */
http_status_code_t order_endpoint__handle(
    struct mg_connection *connection,
    cJSON *order_event_message,
    bool *cancellation_token);