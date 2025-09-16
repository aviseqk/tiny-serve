#include <sys/socket.h>
#include <stdio.h>
#include <errno.h>
#include "log.h"
#include "socket_server.h"


// TODO - maybe make this static function if want visibility to just this .c file
int inet_socket_listen(const char* service, int type, socklen_t *addrlen, int backlog) {
    struct addrinfo hints;
    struct addrinfo *result, *rp;
    int sock_fd, optval, s;
    
    memset(&hints, 0, sizeof(struct addrinfo)); 
    /* setting up for getaddrinfo to get all the possible addresses candidates on the machine with the specified port number (here, service argument, as /etc/services saves ports as services )- IPv4 or IPv6, etc that would be used to setup the socket on this server */
    hints.ai_canonname = NULL;
    hints.ai_addr = NULL;
    hints.ai_next = NULL;
    hints.ai_socktype = type;
    hints.ai_family = AF_UNSPEC;    // unspec, to allow both IPv4 and IPv6
    hints.ai_flags = AI_PASSIVE;

    /*
     * node argument passed as NULL (otherwise, a numerical network address), so that we can get addresses that has wildcard address, enabling the server to listen on any of the host's network address 
     * service argument -> sets the port in each returned address structure
     */
    s = getaddrinfo(NULL, service, &hints, &result);    // returns a linked list with network address structures
    if (s != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
        LOG(LOG_ERROR, "No network address structures found on this host");
        return -1;
    }

    optval = 1; // the value we expect for the socket's option (specified in the call `SOREUSEADDR`) to be changed to.
    for (rp = result; rp != NULL; rp = rp->ai_next) {
        // try to create a socket
        sock_fd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sock_fd == -1)
            continue;

        if (setsockopt(sock_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
            close(sock_fd);
            freeaddrinfo(result);
            perror("setsockopt (inet_socket_listen)");
            LOG(LOG_ERROR, "could not set socket option %s", strerror(errno));
            return -1;
        }

        if (bind(sock_fd, rp->ai_addr, rp->ai_addrlen) == 0)
            break;

        close(sock_fd);
    }

    if (rp != NULL) {
        if (listen(sock_fd, backlog) == -1) {
            freeaddrinfo(result);
            perror("listen (inet_socket_listen)");
            LOG(LOG_ERROR, "listening failed on the socket %s", strerror(errno));
            return -1;
        }
    }
    
    // assigning it to addrlen to be passed back to caller
    if (rp != NULL && addrlen != NULL) {
        *addrlen = rp->ai_addrlen;
    }

    freeaddrinfo(result);
    return (rp == NULL) ? -1 : sock_fd;

}

//static int inet_socket_bind(const char* service, int type, socklen_t addrlen);

char *inet_address_string(const struct sockaddr *addr, socklen_t addrlen, char *addr_str, int addr_str_len) {
    char host[NI_MAXHOST], service[NI_MAXSERV];

    if (getnameinfo(addr, addrlen, host, NI_MAXHOST, service, NI_MAXSERV, NI_NUMERICSERV) == 0) {
        snprintf(addr_str, addr_str_len, "(%s %s)", host, service);
    } else {
        snprintf(addr_str, addr_str_len, "(?UNKNOWN?)");
    }

    return addr_str;
}
