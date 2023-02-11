#include "http_client.h"
#include "stddef.h"
#include "civetweb.h"
#include "http_status_codes.h"
#include "malloc.h"
#include "string.h"

#define RESPONSE_TIMEOUT_MS 1000
#define HTTP_ERROR_BUFFER_SIZE 256
#define RESPONSE_BUFFER_SIZE 9
#define HTTP_VERSION "HTTP/1.0"
#define HTTP_METHOD_GET "GET"

static char error_buffer[HTTP_ERROR_BUFFER_SIZE];
static char response_buffer[RESPONSE_BUFFER_SIZE];

/**
 * @brief Reads the full payload of a given http response (if the remote provides one)
 * @param http_client The client to read the response information from.
 * @return const http_response_t a struct containing response details.
 *         Beware that the payload is dynamically allocated and needs to be freed.
 */
static const http_response_t _read_response(struct mg_connection *http_client)
{
    http_response_t response = {
        .status_code = -1,
        .payload = NULL,
        .payload_length = 0};

    const struct mg_response_info *response_info = mg_get_response_info(http_client);
    if (response_info == NULL)
    {
        printf("Unable to read response information from NULL response.\n");
        return response;
    }

    response.status_code = response_info->status_code;

    // TODO: move response reading this into a dedicated function to lessen spaghetti code

    bool response_has_content = response_info->content_length > 0;
    if (!response_has_content)
    {
        printf("Response does not contain a payload.\n");
        return response;
    }

    printf("Reading response of length %lli bytes/n", response_info->content_length);
    response.payload = (char *)malloc(response_info->content_length);

    // reading message in small buffer sized chunks
    int overall_bytes_read = 0;
    bool entire_payload_received = overall_bytes_read == response_info->content_length;
    while (!entire_payload_received)
    {
        int bytes_read = mg_read(http_client, response_buffer, sizeof(response_buffer));

        bool connection_closed = bytes_read == 0;
        if (connection_closed)
        {
            printf("Connection was closed prematurely. Returning NULL since payload is incomplete.\n");
            return response;
        }

        bool read_error = bytes_read < 0;
        if (read_error)
        {
            printf("Data chunk could not be read. Returning NULL since payload is incomplete.\n");
            return response;
        }

        memcpy(response.payload + overall_bytes_read, response_buffer, bytes_read);

        overall_bytes_read += bytes_read;
        entire_payload_received = overall_bytes_read == response_info->content_length;
        printf("  Read %i bytes (%i/%lli): %s\n", bytes_read, overall_bytes_read, response_info->content_length, response_buffer);
    };

    response.payload_length = overall_bytes_read;
    return response;
}

const http_response_t http_client__invoke_web_request(
    const char *http_method,
    bool use_ssl,
    const char *host,
    int port,
    const char *path)
{
    http_response_t response;
    struct mg_connection *http_client = mg_connect_client(
        host,
        port,
        use_ssl,
        error_buffer, sizeof(error_buffer));

    // this streams a request to the connected host
    mg_printf(http_client, "%s %s " HTTP_VERSION "\r\n\r\n", http_method, path);

    int status = mg_get_response(
        http_client,
        error_buffer,
        sizeof(error_buffer),
        RESPONSE_TIMEOUT_MS);

    bool successful_response = status >= 0;
    if (!successful_response)
    {
        printf("Unable to retrieve response.\n");
        goto close_and_return;
    }

    const struct mg_response_info *response_info = mg_get_response_info(http_client);
    bool request_ok = response_info->status_code == HttpStatus_OK;
    if (!request_ok)
    {
        printf("Received NOK response code: %i (%s)", response_info->status_code, response_info->status_text);
        goto close_and_return;
    }

    response = _read_response(http_client);

close_and_return:
{
    mg_close_connection(http_client);
    return response;
};
}

const http_response_t http_client__get(
    bool use_ssl,
    const char *host,
    int port,
    const char *path
) {
    return http_client__invoke_web_request(
        HTTP_METHOD_GET,
        use_ssl,
        host,
        port,
        path
    );
}

const http_response_t http_client__post(
    bool use_ssl,
    const char *host,
    int port,
    const char *path,
    const char *content_type,
    const char *payload,
    uint16_t payload_length)
{
    http_response_t response = {
        .status_code = -1,
        .payload = NULL,
        .payload_length = 0};

    struct mg_connection *http_client = mg_connect_client(
        host,
        port,
        use_ssl,
        error_buffer, sizeof(error_buffer));

    // https://developer.mozilla.org/en-US/docs/Web/HTTP/Methods/POST
    mg_printf(http_client,
              "POST %s HTTP/1.0\r\n"
              "Content-Type: %s\r\n"
              "Content-Length: %i\r\n"
              "\r\n"
              "%s",
              path, content_type, payload_length, payload);

    bool received_response = mg_get_response(
                                 http_client,
                                 error_buffer,
                                 sizeof(error_buffer),
                                 RESPONSE_TIMEOUT_MS) >= 0;
    if (!received_response)
    {
        printf("Unable to retrieve response: %s.\n", error_buffer);
        return response;
    }
    response = _read_response(http_client);
    if (response.payload != NULL)
    {
        printf("Received: %s", response.payload);
    }

close_and_return:
{
    mg_close_connection(http_client);
    return response;
}
}

void http_client__free(const http_response_t *response)
{
    if (response != NULL)
    {
        free(response->payload);
    }
}