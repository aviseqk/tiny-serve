#ifndef TRUTH_H
#define TRUTH_H

#include <time.h>
#include <stdio.h>
#include <unistd.h>

enum data_bank {
    CPU,
    RAM,
    MEMORY,
    CORES
};

struct response {
    int req_no;
    char* value;
    char* res_generated_timestamp;
};

struct response get_data(enum data_bank input);

void print_response(struct response r);

#endif

