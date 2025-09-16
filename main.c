#include "socket_server.h"
#include "log.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

#define PORT "8765"
#define MAX_REQ_BUF_LEN 1024
#define MAX_RESP_BUF_LEN 1024

int main() {
    int lfd, cl_fd;
    socklen_t addrlen;

    struct sockaddr_storage cl_addr;
    socklen_t cl_addrlen = sizeof(cl_addr);

    /* create the listening socket on the port */
    lfd = inet_socket_listen(PORT, SOCK_STREAM, &addrlen, SOMAXCONN);
    if (lfd == -1) {
        perror("inet_socket_listen (main)");
        LOG(LOG_ERROR, "inet_socket_listen (main) - %s", strerror(errno));
        return 1;
    }

    printf("[Success] server running on port %s\n", PORT);
    printf("[DEBUG] sockaddr -> (length %d)\n", (int)addrlen);
    // TODO add to capture the server socket addr either here or in the socket_server.c module

    /* Main Loop listening for client's connection to this socket connection */
    for (;;) {

        cl_fd = accept(lfd, (struct sockaddr *) &cl_addr, &cl_addrlen);
        if (cl_fd == -1) {
            perror("accept (main)");
            LOG(LOG_DEBUG, "unable to accept client's connect - accept (main) %s", strerror(errno));
            continue;
        }

        /* client's connection is accepted - print info */
        char cl_addr_str[128];
        printf("Client Connected: %s\n", inet_address_string((struct sockaddr *) &cl_addr, cl_addrlen, cl_addr_str, sizeof(cl_addr_str)));
        LOG(LOG_INFO, "client connected: %s", cl_addr_str);

        // TODO have set a buffer for now, add custom protocol or response creation later on

        /* Read the request from the client */
        char buf[MAX_REQ_BUF_LEN];

        ssize_t num_read = read(lfd, buf, sizeof(buf) - 1);     // read from socket file
        if (num_read > 0) {
            buf[num_read] = '\0';
            printf("Received: %s\n", buf);

            // generate a response and send - TODO make custom protocol and add other custom layer later char response[MAX_RESP_BUF_LEN];
            char *response;
            response = "Hello Mr Client, server says heya!\n";

            ssize_t bytes_written = write(cl_fd, response, strlen(response));
            if (bytes_written == -1) {
                perror("write (main)loop");
                LOG(LOG_ERROR, "unable to write to client w addr: %s", cl_addr_str);
            }

            close(cl_fd);
        }

    }

    close(lfd);
    return 0;

}
