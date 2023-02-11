/**
 * @brief This service should demonstrate the issuing of http GET requests 
 */

#pragma once
#include "stdbool.h"

/**
 * @brief Determines the web servers health state by issuing a probing web request
 * 
 * @return true if endpoint was responsive / returned a OK payload
 * @return false if endpoint was unresponsive / returned a NOK payload
 */
bool application_health_service__get_health_state();