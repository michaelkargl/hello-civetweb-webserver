#include "status_controller.h"
#include "../../endpoints/status/status_endpoints.h"
#include "string.h"

#define STATUS_PATH "/status"


static cJSON* _build_request_info_json(const struct mg_request_info *request_info) {
    cJSON *json = cJSON_CreateObject();
    if (!json)
    {
        return NULL;
    }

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

    return json;
}

int status_handler(struct mg_connection *connection, void *data)
{
    bool *cancellation_token = (bool *)data;
    const struct mg_request_info *request_info = mg_get_request_info(connection);
    http_action_result_t action_result;

    cJSON* json = _build_request_info_json(request_info);
    if (!json)
    {
        mg_send_http_error(connection, HttpStatus_InternalServerError, "Server error");
        return HttpStatus_InternalServerError;
    }

    if(IS_HTTP_GET(request_info->request_method)) {
        action_result = status_endpoints__GET_status(json, cancellation_token);
        base_controller__send_action_result(connection, action_result);
    } else {
        mg_send_http_error(connection, HttpStatus_NotFound, NULL);
    }

    cJSON_Delete(json);
    return 0;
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