#include "buffer.h"
#include "lisp_parser.h"
#include "lisp_protocol.h"
#include "stdlib.h"
#include <stdio.h>
#include <string.h>

int run_raw_test(const char *msg) {
  buffer_t buf;
  buf.size = strlen(msg);
  buf.data = strdup(msg); // copy to heap
  buf.len = buf.size;
  buf.pos = 0;

  lisp_object_t *obj = NULL;
  lisp_parse_status_t status = parse_lisp(&buf, &obj);

  if (status == PARSE_OK) {
    printf("Parsed LISP array successfully!\n");
    print_parsed_lisp(obj, 0);
  } else {
    printf("Failed to parse\n");
    free(buf.data);
    return 1;
  }

  // Cleanup
  free(buf.data);
  // resp_free(obj);
  return 0;
}

int main() {

  // Fake LISP messages: *2\r\n$4\r\nSEND\r\n$11\r\nhello world\r\n

   const char *cases[] = {
        "*2\r\n$4\r\nSEND\r\n$11\r\nhello world\r\n",
        "*2\r\n*2\r\n$3\r\nFOO\r\n$3\r\nBAR\r\n$3\r\nBAZ\r\n"
    };

    for (int i = 0; i < 2; i++) {
        printf("----Test %d----\n", i);
        if (run_raw_test(cases[i]) == 0)
            printf("\tSuccess!\n");
        else
            printf("\tFailed\n");
    }
}


