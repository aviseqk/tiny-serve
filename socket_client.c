#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <errno.h>
#include <unistd.h>
#include <stdlib.h>

#define BUF_SIZE 1024
#define LOCAL_HOST "192.168.0.105"

int ephemeral_client_connect(const char* host, const char* service, int type) {
    struct addrinfo hints;
    struct addrinfo *result, *rp;
    int sfd, s;

    memset(&hints, 0, sizeof(struct addrinfo));
    hints.ai_canonname = NULL;
    hints.ai_addr = NULL;
    hints.ai_next = NULL;
    hints.ai_socktype = type;
    hints.ai_family = AF_UNSPEC;

    s = getaddrinfo(host, service, &hints, &result);
    if (s != 0) {
        fprintf(stderr, "getaddrinfo (ephemeral_client_connect) : %s\n",gai_strerror(s));
        errno = ENOSYS;
        return -1;
    }
    
    for (rp = result; rp != NULL; rp = rp->ai_next) {
        sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sfd == -1)
            continue;

        if (connect(sfd, rp->ai_addr, rp->ai_addrlen) != -1) {
            fprintf(stdout, "connected to server fd connect(ephemeral_client_connect)\n");
            break;
        }

        close(sfd);
    }

    freeaddrinfo(result);

    return (rp == NULL) ? -1 : sfd;

}

int main() {
    int sfd;
    size_t len;
    ssize_t num_read;
    char message[16] = "Hello Mr. Server";
    char buf[BUF_SIZE];

    sfd = ephemeral_client_connect(LOCAL_HOST, "8765", SOCK_STREAM);
    if (sfd == -1) {
        perror("could not connect to server socket");
        exit(EXIT_FAILURE);
    }
    printf("connected to server\n");

    len = strlen(message);
    if (write(sfd, message, len) != len) {
        perror("partial write");
    }

    num_read = read(sfd, buf, BUF_SIZE);
    if (num_read == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("[%ld bytes] %.*s\n", (long) num_read, (int)num_read, buf);
}
