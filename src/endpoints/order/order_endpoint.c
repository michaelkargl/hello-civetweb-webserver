#include "order_endpoint.h"

http_status_code_t order_endpoint__handle(
    struct mg_connection *connection,
    cJSON *order_event_message,
    bool *cancellation_token)
{
    cJSON *order = cJSON_GetObjectItem(order_event_message, "data");
    printf("Received order %i for product %s with price %i\n",
           cJSON_GetObjectItem(order, "id")->valueint,
           cJSON_GetObjectItem(order, "product")->valuestring,
           cJSON_GetObjectItem(order, "price")->valueint);
}
