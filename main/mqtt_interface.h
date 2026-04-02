#ifndef MQTT_INTERFACE_H
#define MQTT_INTERFACE_H

#include <stdbool.h>

void mqtt_interface_init(void);
bool mqtt_interface_publish(const char *topic, const char *payload);
bool mqtt_interface_is_connected(void);

#endif // MQTT_INTERFACE_H
