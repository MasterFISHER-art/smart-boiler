#ifndef WEB_SERVER_INTERFACE_H
#define WEB_SERVER_INTERFACE_H

#include <stdbool.h>

void web_server_interface_init(void);
void web_server_interface_publish_status(const char *json_payload);
bool web_server_interface_is_running(void);

#endif // WEB_SERVER_INTERFACE_H
