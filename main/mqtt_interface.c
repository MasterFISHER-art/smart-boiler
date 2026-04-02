#include "mqtt_interface.h"

#include <stddef.h>

static bool s_connected = false;

void mqtt_interface_init(void)
{
    // Placeholder for esp-mqtt client setup.
    s_connected = false;
}

bool mqtt_interface_publish(const char *topic, const char *payload)
{
    (void)topic;
    (void)payload;
    // Publish unavailable in this stub.
    return false;
}

bool mqtt_interface_is_connected(void)
{
    return s_connected;
}
