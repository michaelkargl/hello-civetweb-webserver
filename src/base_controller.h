#pragma once
#include "cJSON.h"
#include "civetweb.h"
#include "string.h"
#include "stdint.h"
#include "http_status_codes.h"
#include "http_methods.h"
#include "action_results.h"
#include "stdbool.h"




/**
 * @brief Sends an action result as HTTP response
 * 
 * @param connection The connection used to send the request.
 * @param action_result An action result containing response details.
 * @return http_status_code_t 
 */
http_status_code_t base_controller__send_action_result(
    struct mg_connection *connection,
    json_action_result_t action_result
);


/**
 * @brief Sends a string HTTP response
 * 
 * @param connection The connection used to send the request.
 * @param http_status_code HTTP status code
 * @param mime_type The HTTP mime type of the payload to be sent
 * @param content The content payload to send
 * @param content_length The length of the @ref content to be sent
 * @return int 
 */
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