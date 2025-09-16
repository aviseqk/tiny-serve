#include "lisp_parser.h"
#include "buffer.h"
#include <stdlib.h>

/* TODO: Refactor all of these parser helper functions to have a stateful incremental mode where they remember the current parsing state and are capable of parsing step by step thus making them resumable.
 * Keep the current stateless mode and add the incremental mode later on, where each helper functions knows context of where it is and what it needs next */

lisp_parse_status_t parse_lisp(buffer_t *buf, lisp_object_t **out) {

  int c = buffer_peek(buf);
  if (c == -1)
    return PARSE_NEEDMORE;

  //printf("DEBUG: pos=%zu, len=%zu, next='%c'\n", buf->pos, buf->len, buf->data[buf->pos]);
  switch (c) {
  case '*':
    buffer_skip(buf, 1);
    return parse_array(buf, out);
  case '$':
    buffer_skip(buf, 1);
    return parse_bulk_string(buf, out);
  case '+':
    buffer_skip(buf, 1);
    return parse_simple_string(buf, out);
  default:
    return PARSE_ERROR;
  }
}

/* parse simple string, meaning a string that has fixed-size
 * status code e.g. +OK\r\n */
lisp_parse_status_t parse_simple_string(buffer_t *buf, lisp_object_t **out) {

  size_t line_len;
  char *line = buffer_read_line(buf, &line_len);
  if (!line)
    return PARSE_NEEDMORE;

  lisp_object_t *obj = malloc(sizeof(lisp_object_t));
  obj->type = LISP_SIMPLE_STRING;
  obj->len = line_len;
  obj->str = malloc(line_len + 1);
  memcpy(obj->str, line, line_len);
  obj->str[line_len] = '\0';
  obj->array = NULL;

  *out = obj;
  return PARSE_OK;
}

/* parse bulk_string, meaning a string that has like length-specified first and
 * then can contain any number of bytes e.g. $5\r\nHELLO\r\n */
lisp_parse_status_t parse_bulk_string(buffer_t *buf, lisp_object_t **out) {
  size_t line_len;
  char *line = buffer_read_line(buf, &line_len);
  if (!line)
    return PARSE_NEEDMORE;

  int str_len = atoi(line);
  if (!buffer_has_remaining(buf, str_len + 2))
    return PARSE_NEEDMORE;

  char *data = buffer_read_bytes(buf, str_len);
  buffer_skip(buf, 2); // to skip /r/n ~ CRLF

  lisp_object_t *obj = malloc(sizeof(lisp_object_t));
  obj->type = LISP_BULK_STRING;
  obj->len = str_len;

  obj->str = malloc(str_len + 1);
  memcpy(obj->str, data, str_len);
  obj->str[str_len] = '\0';

  obj->array = NULL;

  *out = obj;
  return PARSE_OK;
}

lisp_parse_status_t parse_array(buffer_t *buf, lisp_object_t **out) {

  size_t line_len;
  char *len_line = buffer_read_line(buf, &line_len);
  if (!len_line)
    return PARSE_NEEDMORE;

  int array_len = atoi(len_line);
  if (array_len < 0) {
    *out = NULL;
    return PARSE_OK;
  }

  lisp_object_t *obj = malloc(sizeof(lisp_object_t));
  obj->type = LISP_ARRAY;
  obj->len = array_len;
  obj->str = NULL;
  obj->array = malloc(sizeof(lisp_object_t *) * array_len);

  for (int i = 0; i < array_len; i++) {
    lisp_parse_status_t res = parse_lisp(buf, &obj->array[i]);

    if (res != PARSE_OK) {
      for (int j = 0; j < i; j++)
        lisp_free(obj->array[j]);
      free(obj->array);
      free(obj);
      return res;
    }
  }

  *out = obj;
  return PARSE_OK;
}

void lisp_free(lisp_object_t *obj) {
  if (!obj)
    return;
  if (obj->type == LISP_ARRAY) {
    for (int i = 0; i < obj->len; i++)
      lisp_free(obj->array[i]);
    free(obj->array);
  } else if (obj->str) {
    free(obj->str);
  }
  free(obj);
}

/* display the parsed LISP Object */
void print_parsed_lisp(lisp_object_t *obj, int indent) {
  if (!obj) {
    printf("%*s<NULL>\n", indent, "");
    return;
  }

  switch (obj->type) {
  case LISP_ARRAY:
    printf("%*sARRAY len=%d\n", indent, "", obj->len);
    for (int i = 0; i < obj->len; i++) {
      print_parsed_lisp(obj->array[i], indent + 4);
    }
    break;

  case LISP_SIMPLE_STRING:
    printf("%*sSIMPLE_STRING: '%s'\n", indent, "", obj->str);
    break;

  case LISP_BULK_STRING:
    printf("%*sBULK_STRING: '%s'\n", indent, "", obj->str);
    break;

  default:
    printf("%*s<unknown type>\n", indent, "");
  }
}
