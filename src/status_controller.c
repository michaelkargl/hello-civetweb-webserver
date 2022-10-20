#include "status_controller.h"
#include "string.h"

#define STATUS_PATH "/status"

http_status_code_t status_handler(struct mg_connection *connection, void *data)
{
    bool *cancellation_token = (bool *)data;
    const struct mg_request_info *request_info = mg_get_request_info(connection);

    cJSON *json = cJSON_CreateObject();
    if (!json)
    {
        mg_send_http_error(connection, HttpStatus_InternalServerError, "Server error");
        return HttpStatus_InternalServerError;
    }

    printf("GET %s\n", request_info->local_uri);
    cJSON_AddStringToObject(json, "method", request_info->request_method);
    cJSON_AddStringToObject(json, "remote_addr", request_info->remote_addr);
    cJSON_AddNumberToObject(json, "remote_port", request_info->remote_port);
    cJSON_AddStringToObject(json, "remote_user", request_info->remote_user);
    cJSON_AddStringToObject(json, "query", request_info->query_string);
    cJSON_AddNumberToObject(json, "server_port", request_info->server_port);
    cJSON_AddBoolToObject(json, "SslEnabled", request_info->is_ssl);
    cJSON_AddNumberToObject(json, "content_length", request_info->content_length);
    cJSON_AddStringToObject(json, "url", request_info->local_uri);
    cJSON_AddNumberToObject(json, "url_length", strlen(request_info->local_uri));
    cJSON_AddStringToObject(json, "local_uri_raw", request_info->local_uri_raw);
    cJSON_AddNumberToObject(json, "num_headers", request_info->num_headers);
    cJSON_AddStringToObject(json, "version", CIVETWEB_VERSION);

    base_controller__send_json(connection, json);
    cJSON_Delete(json);

    return HttpStatus_OK;
}

void status_controller__register(
    struct mg_context *webserver_context,
    bool *cancellation_token)
{
    mg_set_request_handler(
        webserver_context,
        STATUS_PATH,
        status_handler,
        cancellation_token);
}