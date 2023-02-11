#pragma once
#include "stdbool.h"
#include "stdint.h"
#include "http_status_codes.h"

typedef struct {
    http_status_code_t status_code;
    const char* payload;
    uint16_t payload_length;
} http_response_t;

/**
 * @brief Issues a web request
 * 
 * @param http_method the http method to issue (GET, POST, ...)
 * @param use_ssl whether or not the web request is an https or http call
 * @param host the host address of the remote  server to contact
 * @param port the port of the remote server to contact
 * @param path the endpoint path to contact
 * @return const http_response_t a struct containing response information. Make sure to dispose of it properly
 *         by either using the provided @ref http_client__free util or manually.
 */
const http_response_t http_client__invoke_web_request(const char* http_method, bool use_ssl, const char* host, int port, const char* path);

/**
 * @brief Issues a POST http web request
 * 
 * @param use_ssl whether or not the web request is an https or http call
 * @param host the host address of the remote  server to contact
 * @param port the port of the remote server to contact
 * @param path the endpoint path to contact
 * @param content_type the payloads content type / mime type
 * @param payload the payload to send in the body of the request
 * @param payload_length the length of the payload to be sent
 * @return use @ref http_client__free to dispose of reserved space
 */
const http_response_t http_client__post(
    bool use_ssl,
    const char* host,
    int port,
    const char* path,
    const char* content_type,
    const char* payload,
    uint16_t payload_length
);


/**
 * @brief Issues a http GET request
 * 
 * @param use_ssl 
 * @param host the host address of the remote  server to contact
 * @param port the port of the remote server to contact
 * @param path the endpoint path to contact
 * @return use @ref http_client__free to dispose of reserved space
 */
const http_response_t http_client__get(
    bool use_ssl,
    const char *host,
    int port,
    const char *path
);

/**
 * @brief Helper function to free allocated space for http responses (the payload for instance)
 * @param response a reference to an http response object containing possibly dynamicly allocated data
 */
void http_client__free(const http_response_t* response);