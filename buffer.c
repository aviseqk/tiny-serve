#include "buffer.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int buffer_create(char *msg, buffer_t *buf) {

    if (strlen(msg) > 0) {
        buf->data = strdup(msg);
        buf->size = strlen(msg);
        buf->len = buf->size;
        buf->pos = 0;
        return 1;
    } else
        return 0;
}

int buffer_append(char *msg, buffer_t *buf) {
    if (!msg)
        return 0;

    size_t msg_len = strlen(msg);
    size_t new_len = strlen(msg) + buf->len;
    
    // to check if the buffer needs to be resized for the data
    if (new_len + 1 > buf->size) {
        size_t new_size;
        if (buf->size == 0)
            new_size = msg_len + 1;
        else
            new_size = buf->size;

        while (new_size < new_len + 1)
            new_size = new_size * 2;    // double the buffer until ready for the new data size
        
        char *new_data = realloc(buf->data, new_size);
        if (new_data == NULL)
            return -1;

        buf->data = new_data;
        buf->size = new_size;
    }

    // pointer arithmetic to tell to copy msg_len bytes from msg 
    // into buf->len steps forward in memory from where buf->data points to
    memcpy(buf->data + buf->len, msg, msg_len);
    buf->len = new_len;
    buf->data[buf->len] = '\0';

    return 0;
}

void buffer_init(buffer_t *buf) {
    buf->data = NULL;
    buf->len = 0;
    buf->size = 0;
    buf->pos = 0;
}

int buffer_has_remaining(buffer_t *buf, size_t n) {
    return (buf->len - buf->pos >= n);
}

char buffer_peek(buffer_t *buf) {

    if (buffer_has_remaining(buf, 1))
        return (unsigned char) buf->data[buf->pos];

    // return -1 if buffer has no byte available
    return -1;
}

char *buffer_read_line(buffer_t *buf, size_t *out_len) {
    size_t i;

    for (i = buf->pos; i + 1 < buf->len; i++) {
        if (buf->data[i] == '\r' && buf->data[i+1] == '\n') {
            size_t line_len = i - buf->pos;
            char *line_start = (char *)&buf->data[buf->pos];

            *out_len = line_len;
            buf->pos = i + 2;
            return line_start;
        }
    }
    return NULL;

}

char *buffer_read_bytes(buffer_t *buf, size_t n) {
    if (!buffer_has_remaining(buf, n))
        return NULL;

    char *start = (char *)&buf->data[buf->pos];
    buf->pos += n;

    return start;
}

int buffer_skip(buffer_t *buf, size_t n) {
    if (!buffer_has_remaining(buf, n))
        return 0;

    buf->pos += n;
    return 1;
}
