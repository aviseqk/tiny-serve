#include "data_truth.h"

static int req_counter = 0;
static char* truth[4] = { "12%", "16GiB", "21%", "4" };

struct response get_data(enum data_bank input) {
    struct response result;
    time_t t;

    result.req_no = req_counter;
    if (input== 0) {
        result.value = "Linux x86_64";
    } else {
        result.value = truth[input];
    }

    time(&t);
    result.res_generated_timestamp = ctime(&t);

    req_counter++;
    return result;
}

void print_response(struct response r) {
    printf("[Response]  #%d \t (%s) \t [%s]\n", r.req_no, r.value, r.res_generated_timestamp);
}
