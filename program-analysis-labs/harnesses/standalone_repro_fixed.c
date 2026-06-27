#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "packet_decoder.h"

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s input.bin\n", argv[0]);
        return 2;
    }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror("fopen"); return 2; }
    if (fseek(f, 0, SEEK_END) != 0) return 2;
    long n = ftell(f);
    if (n < 0) return 2;
    rewind(f);
    uint8_t *buf = (uint8_t *)malloc((size_t)n == 0 ? 1 : (size_t)n);
    if (!buf) return 2;
    if (fread(buf, 1, (size_t)n, f) != (size_t)n) { free(buf); return 2; }
    fclose(f);
    int r = packet_audit_decode_fixed(buf, (size_t)n);
    free(buf);
    return r == 0 ? 0 : 1;
}
