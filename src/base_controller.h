#pragma once
#include "cJSON.h"
#include "civetweb.h"
#include "string.h"
#include "stdint.h"
#include "http_status_codes.h"

http_status_code_t base_controller__send_reponse(
    struct mg_connection *connection,
    uint8_t http_status_code,
    const char *mime_type,
    const char *content,
    long long content_length);

/**
 * @brief Sends a json document as a web response
 *
 * @param conn The connection used to send the request.
 * @param json_obj A json object to send.
 * @return int the length of the sent json response
 */
int base_controller__send_json(struct mg_connection *conn, cJSON *json_obj);