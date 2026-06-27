#include <stddef.h>
#include <stdint.h>
#include "packet_decoder.h"

#ifdef __CPROVER__
void *__CPROVER_malloc(size_t size);
void __CPROVER_assume(_Bool assumption);
void __CPROVER_assert(_Bool assertion, const char *description);
size_t nondet_size_t(void);
uint8_t nondet_uint8_t(void);
#endif

/*
 * CBMC teaching harness.
 * The harness deliberately checks the fixed reference decoder. Students are
 * expected to adapt this file for their repair and state assumptions in their
 * report. Bounds match the paper: input length <=64 and unwinding bound 20.
 */
int main(void) {
    uint8_t data[64];
    size_t len = nondet_size_t();
    __CPROVER_assume(len >= 12 && len <= 64);

    for (size_t i = 0; i < len; i++) data[i] = nondet_uint8_t();

    data[0] = 'P'; data[1] = 'A'; data[2] = 'U'; data[3] = 'D';
    data[4] = 1;
    __CPROVER_assume(data[7] >= 12 && data[7] <= len);

    int r = packet_audit_decode_fixed(data, len);
    __CPROVER_assert(r >= -128, "decoder returns bounded status code");
    return 0;
}
