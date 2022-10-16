#include <unistd.h>
#include "stdio.h"
#include "string.h"
#include "stdbool.h"
#include "cJSON.h"
#include "civetweb.h"

#define PORT "8888,8884"
#define STATUS_URI "/status"
#define EXIT_URI "/exit"

static bool _cancellation_requested = false;

static int send_json(struct mg_connection *conn, cJSON *json_obj)
{
    char *json_str = cJSON_PrintUnformatted(json_obj);
    size_t json_str_len = strlen(json_str);

    mg_send_http_ok(conn, "application/json; charset=utf-8", json_str_len);
    mg_write(conn, json_str, json_str_len);

    cJSON_free(json_str);
    return (int)json_str_len;
}

static int _status_handler(struct mg_connection *conn, void *cbdata)
{
    const struct mg_request_info *request_info = mg_get_request_info(conn);

    cJSON *obj = cJSON_CreateObject();
    if (!obj)
    {
        mg_send_http_error(conn, 500, "Server error");
        return 500;
    }

    printf("GET %s\n", request_info->local_uri);
    cJSON_AddStringToObject(obj, "method", request_info->request_method);
    cJSON_AddStringToObject(obj, "remote_addr", request_info->remote_addr);
    cJSON_AddNumberToObject(obj, "remote_port", request_info->remote_port);
    cJSON_AddStringToObject(obj, "remote_user", request_info->remote_user);
    cJSON_AddStringToObject(obj, "query", request_info->query_string);
    cJSON_AddNumberToObject(obj, "server_port", request_info->server_port);
    cJSON_AddBoolToObject(obj, "SslEnabled", request_info->is_ssl);
    cJSON_AddNumberToObject(obj, "content_length", request_info->content_length);
    cJSON_AddStringToObject(obj, "url", request_info->local_uri);
    cJSON_AddNumberToObject(obj, "url_length", strlen(request_info->local_uri));
    cJSON_AddStringToObject(obj, "local_uri_raw", request_info->local_uri_raw);
    cJSON_AddNumberToObject(obj, "num_headers", request_info->num_headers);
    cJSON_AddStringToObject(obj, "version", CIVETWEB_VERSION);

    send_json(conn, obj);
    cJSON_Delete(obj);

    return 200;
}

static int _exit_handler(struct mg_connection *conn, void *cbdata)
{
    printf("[ExitHandler]: Handling " EXIT_URI " request.\n");
    _cancellation_requested = true;
    return 0;
}

static int log_message(const struct mg_connection *conn, const char *message)
{
    printf("[log_message]: %s", message);
    return 1;
}

static void application()
{
    // blocking the root thread from closing
    for (__uint8_t iteration_counter = 1; !_cancellation_requested; iteration_counter++)
    {
        fprintf(stdout, ".");
        bool ten_in_a_row = iteration_counter % 10 == 0;
        if (ten_in_a_row)
        {
            fprintf(stdout, "\n");
        }
        fflush(stdout);
        fflush(stderr);
        sleep(1);
    }
}

static int host_web_application(const char *webserver_options[], void (*application_fn)())
{
    mg_init_library(0);

    struct mg_callbacks callbacks;
    memset(&callbacks, 0, sizeof(callbacks));
    callbacks.log_message = log_message;

    fprintf(stdout, "Starting web server...\n");
    struct mg_context *ctx = mg_start(&callbacks, 0, webserver_options);
    {
        if (ctx == NULL)
        {
            fprintf(stderr, "Cannot start CivetWeb - mg_start failed.\n");
            return 1;
        }

        fprintf(stdout, "initializing request handlers...\n");
        mg_set_request_handler(ctx, STATUS_URI, _status_handler, 0);
        mg_set_request_handler(ctx, EXIT_URI, _exit_handler, 0);

        application_fn();
    }

    mg_stop(ctx);
    fprintf(stdout, "Server stopped.\n");
    fprintf(stdout, "Bye!\n");
    return 0;
}

int main()
{
    const char *options[] = {"listening_ports",
                             PORT,
                             "request_timeout_ms",
                             "10000",
                             "error_log_file",
                             "error.log",
                             0};
    return host_web_application(options, application);
}