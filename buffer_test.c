#include "buffer.h"

void test_buffer_util() {
    const char* raw = "hello\r\nworld\r\namanda\r\nEND";
    buffer_t buf = {
        .data = raw,
        .len = strlen(raw),
        .pos = 0
    };

    printf("Initial Buffer: Len: %zu Pos:%zu\n", buf.len, buf.pos);

    printf("[TEST 1]: peek method \n");
    int c = buffer_peek(&buf);
    printf("\tPeek: %c\n", c);


    printf("[TEST 2]: read first line \n");
    size_t line_len;
    char *line1 = buffer_read_line(&buf, &line_len);
    printf("\tLine1: %.*s (len=%zu)\n", (int)line_len, line1, line_len);

    printf("[TEST 3]: read second line \n");
    char *line2 = buffer_read_line(&buf, &line_len);
    printf("\tLine2: %.*s (len=%zu)\n", (int)line_len, line2, line_len);

    printf("[TEST 4]: read 6 bytes line \n");
    char *bytes = buffer_read_bytes(&buf, 6);
    if (bytes)
        printf("\tBytes: %.*s \n", 6, bytes);
    
    printf("[TEST 5]: skipping a byte \n");
    if (buffer_skip(&buf, 1))
        printf("\tSkipped 1, pos=%zu\n", buf.pos);
    else
        printf("\tSkip failed (not enough data)\n");


    printf("Final pos=%zu of %zu\n", buf.pos, buf.len);

}

int main() {
    test_buffer_util();
    return 0;
}
