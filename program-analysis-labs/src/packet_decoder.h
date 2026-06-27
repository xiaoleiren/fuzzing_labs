#ifndef PACKET_DECODER_H
#define PACKET_DECODER_H

#include <stddef.h>
#include <stdint.h>

int packet_audit_decode(const uint8_t *data, size_t len);
int packet_audit_decode_fixed(const uint8_t *data, size_t len);

#endif
