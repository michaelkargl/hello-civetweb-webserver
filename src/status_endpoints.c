#include "status_endpoints.h"
#include "stdio.h"

json_action_result_t status_endpoints__GET_status(
    cJSON* payload,
    bool* cancellation_token
) {
    const char* method = cJSON_GetObjectItem(payload, "method")->valuestring;
    const char* uri = cJSON_GetObjectItem(payload, "url")->valuestring;
    printf("%s %s\n", method, uri);

    return (json_action_result_t) {
        .status_code = HttpStatus_OK,
        .payload = payload
    };
}