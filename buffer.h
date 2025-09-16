#ifndef BUFFER_H
#define BUFFER_H

#include "stddef.h"
#include "stdio.h"
#include "string.h"

/* a custom struct defined to store whatever comes from the socket 
 * which also keeps track of how much of it has been consumed by the parser in case of
 * partial reads or incomplete requests
 * this struct would be retained as a value in client's state in main loop
 * */
typedef struct {
    char *data;     // allocated byte array
    size_t size;    // total size of the allocated array
    size_t len;     // count of bytes currently filed
    size_t pos;     // current read position (for parser, or any reader)
} buffer_t;

// buffer utility functions


int buffer_create(char *msg, buffer_t *buf);

int buffer_append(char *msg, buffer_t *buf);

int buffer_has_remaining(buffer_t *buf, size_t n);

char buffer_peek(buffer_t *buf);

char *buffer_read_line(buffer_t *buf, size_t *out_len);

char *buffer_read_bytes(buffer_t *buf, size_t n);

int buffer_skip(buffer_t *buf, size_t n);

#endif
