#include <stddef.h>
#include <stdint.h>
#include "packet_decoder.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    (void)packet_audit_decode(data, size);
    return 0;
}
