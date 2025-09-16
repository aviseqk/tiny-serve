#include "lisp_protocol.h"

char* str = "3\r\n$6\r\nKV\r\n$4\r\nKEY\r\n$2\r\n27\r\n";


response_t handle_ping(const request_t *req) {
    response_t resp;
    resp.obj = make_simple_string("PONG");
    return resp;
}

response_t handle_send(const request_t *req) {
    response_t resp;
    if (req->argc < 1) {
        lisp_object_t *err = make_error("Missing argument");
        resp.obj = err;
        return resp;
    }
    // echoing back for now
    resp.obj = make_bulk_string(req->argv[0]);
    return resp;
}

response_t handle_set(const request_t *req) {
    response_t resp;
    if (req->argc < 1) {
        lisp_object_t *err = make_error("Missing argument");
        resp.obj = err;
        return resp;
    }
    resp.obj = make_simple_string("OK");
    return resp;
}

response_t handle_get(const request_t *req) {
    response_t resp;
    if (req->argc < 1) {
        lisp_object_t *err = make_error("Missing argument");
        resp.obj = err;
        return resp;
    }
    // echoing back for now
    resp.obj = make_bulk_string(req->argv[0]);
    return resp;
}


static command_entry_t command_table[] = {
    {"PING", handle_ping},
    {"SEND", handle_send},
    {"GET", handle_get},
    {"SET", handle_set},
};

response_t protocol_dispatch(lisp_object_t *obj) {
    request_t req = request_from_lisp(obj);

    // compare for if the command is valid to be handled
    for (int i = 0; i < 4; i++) {
        if (strcmp(req.command, command_table[i].command) == 0) {
            return command_table[i].handler(&req);
        } 
    }
    
    response_t res = {0};
    make_simple_string("Unknown Command");
    return res;
}

/* TODO: Implement the incremental parsing logic later on, when the helper functions of parser are stateful and intelligent enough to know where to start from and where they left on previously and that */
/* 
protocol_result_state_t protocol_inc_parse(lisp_protocol_state_t *pstate, buffer_t *buf, lisp_object_t **out_req) {
    
}
*/

protocol_result_state_t protocol_parse(lisp_protocol_state_t *pstate, buffer_t *buf, lisp_object_t **out_req) {

    lisp_parse_status_t status = parse_lisp(buf, out_req);

    switch(status) {
        
        case PARSE_NEEDMORE:
            return PROTOCOL_INCOMPLETE;

        case PARSE_ERROR:
            return PROTOCOL_ERROR;

        case PARSE_OK:
            return PROTOCOL_COMPLETE;

        default:
            return PROTOCOL_ERROR;
    }

}

request_t request_from_lisp(lisp_object_t *obj) {
    request_t req = {0};

    if (obj->type != LISP_ARRAY || obj->len < 1)
        return req;

    req.command = obj->array[0]->str;
    req.argc = obj->len - 1;

    req.argv = malloc(sizeof(char *) * req.argc);

    for(int i = 0; i < req.argc; i++) {
        req.argv[i] = obj->array[i]->str;
    }

    return req;
}

lisp_object_t *alloc_lisp_object(lisp_type_t type) {
    lisp_object_t *obj = malloc(sizeof(lisp_object_t));

    obj->type = type;
    obj->array = NULL;
    obj->str = NULL;
    obj->len = 0;

    return obj;
}


lisp_object_t *make_bulk_string(const char *s) {
    lisp_object_t *obj = alloc_lisp_object(LISP_BULK_STRING);
    obj->len = strlen(s);
    obj->str = strdup(s);
    return obj;
}

lisp_object_t *make_error(const char *msg) {
    lisp_object_t *obj = alloc_lisp_object(LISP_ERROR);
    obj->str = strdup(msg);
    obj->len = strlen(msg);
    return obj;
}

lisp_object_t *make_simple_string(const char *s) {
    lisp_object_t *obj = alloc_lisp_object(LISP_SIMPLE_STRING);
    obj->len = strlen(s);
    obj->str = strdup(s);
    return obj;
}

lisp_object_t *make_integer(long long val) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%lld", val);

    lisp_object_t *obj = alloc_lisp_object(LISP_INTEGER);
    obj->len = strlen(buf);
    obj->str = strdup(buf);
    return obj;
}

lisp_object_t *make_array(int len) {
    lisp_object_t *obj = alloc_lisp_object(LISP_ARRAY);
    obj->len = len;
    obj->array = calloc(len, sizeof(lisp_object_t *));
    return obj;
}


void protocol_init(lisp_protocol_state_t *pstate) {
    pstate->state = READ_TYPE;
    pstate->current = NULL;
}


void protocol_reset(lisp_protocol_state_t *pstate) {
    if (pstate->current != NULL) {
        lisp_free(pstate->current);
        pstate->current = NULL;
    }
    pstate->state = READ_TYPE;
}


int serialize_lisp(lisp_object_t *obj, char *out, size_t maxlen) {
    int written = 0;
    int n = 0;
    
    switch(obj->type) {

        case LISP_ERROR:
            n = snprintf(out, maxlen, "-ERR%s\r\n", obj->str);
            break;

        case LISP_ARRAY:
            n = snprintf(out, maxlen, "*%d\r\n", obj->len);
            written += n;
            for (int i = 0; i < obj->len; i++) {
                n = serialize_lisp(obj->array[i], out + written, maxlen - written);

                written += n;
            }
            return written;

        case LISP_SIMPLE_STRING:
            n = snprintf(out, maxlen, "+%s\r\n", obj->str);
            break;

        case LISP_BULK_STRING:
            if (obj->str == NULL) {
                n = snprintf(out, maxlen, "$-1\r\n");
            } else {
                n = snprintf(out, maxlen, "$%d\r\n%s\r\n", obj->len, obj->str);
            }
            break;

        case LISP_INTEGER:
            n = snprintf(out, maxlen, ":%d\r\n", atoi(obj->str));
            break;
    }

    written += n;
    return written;
}

