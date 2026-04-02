#include "web_server_interface.h"

#include <stddef.h>

static bool s_running = false;

void web_server_interface_init(void)
{
    // Placeholder for esp_http_server start.
    s_running = false;
}

void web_server_interface_publish_status(const char *json_payload)
{
    (void)json_payload;
    // Placeholder for websocket/broadcast integration.
}

bool web_server_interface_is_running(void)
{
    return s_running;
}
