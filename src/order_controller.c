#include "order_controller.h"
#include "stdio.h"

#define ORDER_PATH "/order"
#define ORDER_INPUT_MESSAGE_BUFFER 1024
#define ORDER_DEBUG_MODE_ENABLED false

static http_status_code_t _order_handler(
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

static cJSON *_parse_request_data(struct mg_connection *connection)
{
    char message_buffer[ORDER_INPUT_MESSAGE_BUFFER];

    bool read_successful = mg_read(connection, message_buffer, sizeof(message_buffer) - 1) > 0;
    if (!read_successful)
    {
        mg_send_http_error(connection, 400, "%s", "The request payload could not be read!");
        return NULL;
    }

    cJSON *request_data = cJSON_Parse(message_buffer);
    if (request_data == NULL)
    {
        mg_send_http_error(connection, 400, "Erroneous JSON received: %s", cJSON_GetErrorPtr());
        return NULL;
    }

#if (ORDER_DEBUG_MODE_ENABLED == true)
    const char *json_message = cJSON_PrintUnformatted(request_data);
    {
        printf("Received json request: %s\n", json_message);
    }
    cJSON_free((char *)json_message);
#endif

    return request_data;
}

/**
 * @note To make this example simpler, we assume the happy path.
 *       Only very rough error checking is done.
 *       To help with development, here's a happy-path curl command:
 *       curl -iX POST http://localhost:8888/order -d '{"topic": "bla", "data": { "id":535, "Product":"Thing 535", "Price":633050295 } }'
 */
http_status_code_t order_handler(struct mg_connection *connection, void *data)
{
    bool *cancellation_token = (bool *)data;

    cJSON *order_event_message = _parse_request_data(connection);
    if (order_event_message == NULL)
    {
        return HttpStatus_InternalServerError;
    }

    _order_handler(connection, order_event_message, cancellation_token);
    cJSON_Delete(order_event_message);

    base_controller__send_reponse(connection, HttpStatus_OK, NULL, NULL, 0);
    return HttpStatus_OK;
}

void order_controller__register(
    struct mg_context *webserver_context,
    bool *cancellation_token)
{
    mg_set_request_handler(
        webserver_context,
        ORDER_PATH,
        order_handler,
        cancellation_token);
}