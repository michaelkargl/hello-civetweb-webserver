#pragma once
#include "action_results.h"
#include "stdbool.h"


/**
 * @brief Handles a GET status web request
 * 
 * @param request_data an optional request_data object
 * @param cancellation_token reference to a cancellation token to be used to detect or
 *                           request cancellation.
 * @return json_action_result_t A structure representing the result of an HTTP request action.
 */
json_action_result_t status_endpoints__GET_status(
    cJSON* request_data,
    bool* cancellation_token
);