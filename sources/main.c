#include "sockets.h"
#include <stdio.h>

int main (void) {
    Server myServer = {0};
    
    if (socket_create(&myServer.socket, "0.0.0.0", 8080) == -1) { return -1; }
    printf("Echo server online! Listening on %s:%u\n", myServer.socket.ip, myServer.socket.port);

    while (1) {
        if (socket_init(&myServer.socket, &myServer.client) == -1) { return -1; }
        pid_t pid = fork();
        if (pid == 0) {
            close(myServer.socket.fd);
            while (1) {
                myServer.data.bytes_received = recv(myServer.client.fd, myServer.data.message, sizeof(myServer.data.message), 0);
                myServer.data.bytes_sent = send(myServer.client.fd, myServer.data.message, myServer.data.bytes_received, 0);
                if (myServer.data.bytes_received <= 0) { break; }
            }
            close(myServer.client.fd);
            _exit(0);
        } 
        else if (pid == -1) { printf("Error while trying to create a new process.\n"); close(myServer.client.fd); }
        else {
            close(myServer.client.fd);
            printf("Client connected. IP/Port: %s:%u. Process PID: %d.\n", myServer.client.ip, myServer.client.port, pid);
        }
    }

    return 0;
}