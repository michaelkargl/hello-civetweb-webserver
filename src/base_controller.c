#include "base_controller.h"
#include "http_status_codes.h"

http_status_code_t base_controller__send_action_result(
    struct mg_connection *connection,
    json_action_result_t action_result
) {
    return base_controller__send_json(connection, action_result.payload);
}

http_status_code_t base_controller__send_reponse(
    struct mg_connection *connection,
    uint8_t http_status_code,
    const char *mime_type,
    const char *content,
    long long content_length)
{
    if (http_status_code == HttpStatus_OK)
    {
        mg_send_http_ok(connection, mime_type, content_length);
    }
    else
    {
        mg_send_http_error(connection, http_status_code, "%s", content);
    }

    mg_write(connection, content, content_length);
}

int base_controller__send_json(struct mg_connection *connection, cJSON *json_obj)
{
    char *json_str = cJSON_PrintUnformatted(json_obj);
    size_t json_str_len = strlen(json_str);

    base_controller__send_reponse(
        connection,
        HttpStatus_OK,
        "application/json; charset=utf-8",
        json_str, json_str_len);

    cJSON_free(json_str);
    return (int)json_str_len;
}
