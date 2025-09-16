#ifndef LISP_PARSER_H
#define LISP_PARSER_H

#include "log.h"
#include "buffer.h"

typedef enum {
    PARSE_OK,
    PARSE_NEEDMORE,
    PARSE_ERROR
} lisp_parse_status_t;

typedef enum {
  LISP_SIMPLE_STRING,
  LISP_ARRAY,
  LISP_ERROR,
  LISP_INTEGER,
  LISP_BULK_STRING,
} lisp_type_t;

typedef enum {
    READ_TYPE,
    READ_LEN,
    READ_DATA,
    COMPLETE,
    READ_ERROR,
} lisp_parse_state_t;

typedef struct lisp_object {
  lisp_type_t type;
  int len;
  char *str;
  struct lisp_object **array;
} lisp_object_t;


// build request object from the input lisp string
lisp_parse_status_t parse_lisp(buffer_t *buf, lisp_object_t **out);

lisp_parse_status_t parse_simple_string(buffer_t *buf, lisp_object_t **out);

lisp_parse_status_t parse_bulk_string(buffer_t *buf, lisp_object_t **out);

lisp_parse_status_t parse_array(buffer_t *buf, lisp_object_t **out);

void lisp_free(lisp_object_t *obj);



void print_parsed_lisp(lisp_object_t *obj, int indent);

#endif
