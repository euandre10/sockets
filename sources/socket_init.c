#include "sockets.h"

int socket_init (Socket *s, Client *c) {
    if (!s || !c) { return -1; }

    c->size = sizeof(c->addr);
    c->fd = accept(s->fd, (struct sockaddr *)&c->addr, &c->size);
    if (c->fd != -1) {
        inet_ntop(AF_INET, &c->addr.sin_addr, c->ip, sizeof(c->ip));
        c->id++;
        c->port = ntohs(c->addr.sin_port);
    } else { return -1; }

    return 0;
}