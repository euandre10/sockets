#ifndef SOCKETS_H
    #define SOCKETS_H

    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <netinet/in.h>
    #include <unistd.h>
    #include <stdlib.h>

    typedef struct Data {
        char message[1024];
        ssize_t bytes_received, bytes_sent;
    } Data;

    typedef struct Client {
        char ip[INET_ADDRSTRLEN];
        int fd;
        struct sockaddr_in addr;
        socklen_t size;
        unsigned short int port, id, active;
    } Client;

    typedef struct Socket {
        char ip[INET_ADDRSTRLEN];
        int fd;
        struct sockaddr_in addr;
        socklen_t size;
        unsigned short int port;
    } Socket;

    typedef struct Server {
        Socket socket;
        Client client;
        Data data;
    } Server;

    int     socket_create   (Socket *s, const char *ip, unsigned short int port);
    int     socket_init     (Socket *s, Client *c);

#endif