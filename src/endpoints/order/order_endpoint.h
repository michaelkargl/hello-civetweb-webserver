#include "civetweb.h"
#include "http_status_codes.h"
#include "cJSON.h"
#include "stdbool.h"

http_status_code_t order_endpoint__handle(
    struct mg_connection *connection,
    cJSON *order_event_message,
    bool *cancellation_token);