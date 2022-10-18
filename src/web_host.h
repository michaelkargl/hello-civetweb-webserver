#pragma once
#include "stdbool.h"

int host_web_application(
    const char *webserver_options[],
    void (*application_fn)(bool *),
    bool *_cancellation_token);