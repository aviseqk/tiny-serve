#ifndef CLIENT_CONN_H
#define CLIENT_CONN_H

#include "lisp_protocol.h"
#include "buffer.h"

typedef struct {
    int fd;
    buffer_t buffer;
    lisp_protocol_state_t pstate;
} conn_t;


#endif
