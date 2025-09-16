#ifndef INET_SOCKET_SERVER_H
#define INET_SOCKET_SERVER_H
#include <sys/socket.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <netdb.h>

static struct socket_server {
    struct sockaddr_in addr;
} server_socket_object;

int inet_socket_listen(const char* service, int type, socklen_t *addrlen, int backlog);

static int inet_socket_bind(const char* service, int type, socklen_t addrlen);

char *inet_address_string(const struct sockaddr *addr, socklen_t addrlen, char *addr_str, int addr_str_len);

#endif

