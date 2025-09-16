#include "data_truth.h"

int main() {
    struct response r;

    r = get_data(CPU);
    print_response(r);
    sleep(10);
    r = get_data(RAM);
    print_response(r);
    sleep(30);
    r = get_data(MEMORY);
    print_response(r);
    sleep(80);
    r = get_data(CORES);
    print_response(r);
}
