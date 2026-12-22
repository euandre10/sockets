#include "sockets.h"
#include <string.h>

int socket_create (Socket *s, const char *ip, unsigned short int port) {
    if (!s || !ip || port <= 0) { return -1; }

    memcpy(s->ip, ip, strlen(ip) + 1);
    s->fd = socket(AF_INET, SOCK_STREAM, 0);
    if (s->fd < 0) { return -1; }
    s->addr.sin_family = AF_INET;
    s->addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &s->addr.sin_addr);
    s->size = sizeof(s->addr);
    s->port = port;

    if (bind(s->fd, (struct sockaddr *)&s->addr, s->size) != 0 || listen(s->fd, 5) != 0) { close(s->fd); return -1; };

    return 0;
}