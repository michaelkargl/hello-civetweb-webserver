#pragma once
#include "stdbool.h"
#include "stdint.h"

/**
 * @brief Starts a web server and provides a host for a function to run
 * @param webserver_options options to pass to the web server (port, timeout, ...)
 * @param application_fn a pointer to the applications function returning 0 on success and a value >0 on failure
 * @param _cancellation_token a pointer to a token to signal the wish to cancel 
 *                            the currently running instruction.
 * @return 0 if the cann was successful
 * @return >0 if it was unsuccessful
 */
int web_host__start(
    const char *webserver_options[],
    uint16_t (*application_fn)(bool *),
    bool *_cancellation_token);


/**
 * @brief Request the web server to shut down gracefully
 *        by issuing a cancelation request to all long running
 *        processes.
 */
void web_host__stop();