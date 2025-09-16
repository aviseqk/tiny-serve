/* The Application Layer PROTOCOL File
 *
 * `Least Intelligent Server Protocol` a.k.a LISP
 * this would be specific to one client/ one connection
 * so one client would keep one lisp_protocol_state_t object for itself,
 * and based on state, the connection would decide what to do
 *
 * Responsibilites of Protocol Layer
 * 1. Maintain a state of protocol state per connection
 * 2. Converts parsing state to a protocol result state the connection cares about to make decisions about handling
 * 3. gives instructions to parser to work on the object
 * 3. Delegate to translate raw bytes to structured request object
 * 4. Serialize, i.e. translate structured response objects to raw bytes
 * 5. Handle errors, incomplete requests or malformed input
 * */

#ifndef LISP_PROTO_H
#define LISP_PROTO_H

#include "stdlib.h"
#include "lisp_parser.h"
#include "buffer.h"

/* NOTE: Design Choice Question: Do I keep my parser stateless or make it incremental
 * 1. Stateless -> A request comes in as raw bytes, parses tries to parse into protocol object, its either complete or more data is required. 
 *    if more is required, no state of current parsing is persisted, rather next time more data arrives, parser tries to start from the beginning.
 * 2. Stateful / Incremental Parser -> Raw bytes show up, parser parses it, and saves till the point it was able to parse, next time more data
 *    arrives, parser resumes from the last parsed position and increments on the current parsed object. 
 *  
 *    This `lisp_parse_state_t` object allows the parser to keep track of what place it was in previous parsing, so to do Incremental Parsing
 * */

/* TODO: Note this state object would be truly used when the incremental parsing logic has been implemented, then storing the current object in this object makes sense so that logic of resumability in parsing can be added on */
typedef struct {
    lisp_parse_state_t state;
    lisp_object_t *current;
} lisp_protocol_state_t;

typedef enum {
    PROTOCOL_INCOMPLETE,
    PROTOCOL_COMPLETE,
    PROTOCOL_ERROR,
} protocol_result_state_t;

typedef struct request_t {
    char *command;      // like SEND, PING, GET, SET
    int argc;           // no of arguments
    char **argv;        // arguments array
} request_t;


/* NOTE: response_t is a thin wrapper around lisp_object_t as the response structure is fairly simple, if it was complex like http or gRPC protocols, then this struct would store all fields like data, error, status and all and then would be converted to the protocol-native like lisp_object_t struct to be then serialized */
typedef struct response_t {
    lisp_object_t *obj;
} response_t;

// defining a pointer to a function that is the interface of the every command-specific handler functions
typedef response_t (*command_handler_t)(const request_t *req);

typedef struct command_entry_t {
    const char* command;
    command_handler_t handler;
} command_entry_t;

request_t request_from_lisp(lisp_object_t *obj);

response_t protocol_dispatch(lisp_object_t *obj);

lisp_object_t lisp_from_response(response_t res);


void protocol_init(lisp_protocol_state_t *pstate);

void protocol_reset(lisp_protocol_state_t *pstate);

protocol_result_state_t protocol_parse(lisp_protocol_state_t *pstate, buffer_t *buf, lisp_object_t **out_req);

protocol_result_state_t protocol_inc_parse(lisp_protocol_state_t *pstate, buffer_t *buf, lisp_object_t **out_req);


// to build lisp object from to-be outputted response object
lisp_object_t *alloc_lisp_object(lisp_type_t type);

lisp_object_t *make_simple_string(const char *s);

lisp_object_t *make_bulk_string(const char *s);

lisp_object_t *make_array(int len);

lisp_object_t *make_error(const char *msg);

lisp_object_t *make_integer(long long val);

int serialize_lisp(lisp_object_t *obj, char *out, size_t maxlen);


#endif
