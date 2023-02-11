#pragma once
#include "http_status_codes.h"
#include "cJSON.h"

/**
 * @brief Represents the result of an http action in the form of a json object
 */
typedef struct
{
    http_status_code_t status_code; // response status code
    cJSON *payload;                 // response payload
} http_action_result_t;
