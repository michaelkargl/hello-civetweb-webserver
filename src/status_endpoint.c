#include "status_endpoint.h"
#include "string.h"
#include "cJSON.h"

static int send_json(struct mg_connection *conn, cJSON *json_obj)
{
    char *json_str = cJSON_PrintUnformatted(json_obj);
    size_t json_str_len = strlen(json_str);

    mg_send_http_ok(conn, "application/json; charset=utf-8", json_str_len);
    mg_write(conn, json_str, json_str_len);

    cJSON_free(json_str);
    return (int)json_str_len;
}

int status_handler(struct mg_connection *conn, void *cbdata)
{
    bool *cancellation_token = (bool *)cbdata;
    const struct mg_request_info *request_info = mg_get_request_info(conn);

    cJSON *obj = cJSON_CreateObject();
    if (!obj)
    {
        mg_send_http_error(conn, 500, "Server error");
        return 500;
    }

    printf("GET %s\n", request_info->local_uri);
    cJSON_AddStringToObject(obj, "method", request_info->request_method);
    cJSON_AddStringToObject(obj, "remote_addr", request_info->remote_addr);
    cJSON_AddNumberToObject(obj, "remote_port", request_info->remote_port);
    cJSON_AddStringToObject(obj, "remote_user", request_info->remote_user);
    cJSON_AddStringToObject(obj, "query", request_info->query_string);
    cJSON_AddNumberToObject(obj, "server_port", request_info->server_port);
    cJSON_AddBoolToObject(obj, "SslEnabled", request_info->is_ssl);
    cJSON_AddNumberToObject(obj, "content_length", request_info->content_length);
    cJSON_AddStringToObject(obj, "url", request_info->local_uri);
    cJSON_AddNumberToObject(obj, "url_length", strlen(request_info->local_uri));
    cJSON_AddStringToObject(obj, "local_uri_raw", request_info->local_uri_raw);
    cJSON_AddNumberToObject(obj, "num_headers", request_info->num_headers);
    cJSON_AddStringToObject(obj, "version", CIVETWEB_VERSION);

    send_json(conn, obj);
    cJSON_Delete(obj);

    return 200;
}