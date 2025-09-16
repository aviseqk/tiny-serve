#include <stdio.h>
#include "lisp_protocol.h"

// Helper to run a command through dispatch + serialization
void test_command(const char *cmd, const char *arg) {
    printf("=== Testing command: %s %s ===\n", cmd, arg ? arg : "");

    // Build request
    lisp_object_t *req = make_array(arg ? 2 : 1);
    req->array[0] = make_bulk_string(cmd);
    if (arg) {
        req->array[1] = make_bulk_string(arg);
    }

    // Dispatch
    response_t resp = protocol_dispatch(req);

    // Serialize
    char buf[256];
    int n = serialize_lisp(resp.obj, buf, sizeof(buf));

    buf[n] = '\0';
    printf("Serialized Response: %s\n\n", buf);

    // Cleanup
    lisp_free(req);
    lisp_free(resp.obj);
}

// Test raw serialization of types
void test_serialization() {
    printf("=== Testing raw serialization ===\n");

    char buf[256];

    lisp_object_t *s = make_simple_string("OK");
    int n = serialize_lisp(s, buf, sizeof(buf));
    buf[n] = '\0';
    printf("Simple String: %s", buf);
    lisp_free(s);

    lisp_object_t *e = make_error("Bad thing happened");
    n = serialize_lisp(e, buf, sizeof(buf));
    buf[n] = '\0';
    printf("Error: %s", buf);
    lisp_free(e);

    lisp_object_t *b = make_bulk_string("hello");
    n = serialize_lisp(b, buf, sizeof(buf));
    buf[n] = '\0';
    printf("Bulk String: %s", buf);
    lisp_free(b);

    lisp_object_t *i = make_integer(42);
    n = serialize_lisp(i, buf, sizeof(buf));
    buf[n] = '\0';
    printf("Integer: %s", buf);
    lisp_free(i);

    lisp_object_t *arr = make_array(2);
    arr->array[0] = make_simple_string("FOO");
    arr->array[1] = make_bulk_string("BAR");
    n = serialize_lisp(arr, buf, sizeof(buf));
    buf[n] = '\0';
    printf("Array: %s\n", buf);
    lisp_free(arr);

    printf("\n");
}

int main(void) {
    // Check handlers
    test_command("PING", NULL);
    test_command("SEND", "hello world");
    test_command("SET", "mykey");
    test_command("GET", "mykey");
    //test_command("UNKNOWN", NULL);

    // Check serialization coverage
    test_serialization();

    return 0;
}
