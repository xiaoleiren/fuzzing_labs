#include "packet_decoder.h"
#include <stddef.h>
#include <stdint.h>

/*
 * CBMC-oriented proof view of the repaired decoder.
 *
 * This file intentionally mirrors the relevant repair logic in
 * packet_decoder_fixed.c while avoiding standard-library modeling details.
 * The lab uses it to show that verification requires an explicit model:
 * input length is bounded by the harness, loops are unwound by CBMC, and
 * allocation/copy behavior is represented by simple bounded operations.
 */

typedef struct {
    uint32_t state;
    uint8_t last_type;
    uint8_t active;
} session_t;

static uint16_t rd16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static int bytes_available(size_t off, size_t need, size_t len) {
    return off <= len && need <= len - off;
}

static int checksum8_bounded(const uint8_t *p, size_t n) {
    unsigned s = 0;
    for (size_t i = 0; i < n; i++) s = (s + p[i]) & 0xffu;
    return (int)s;
}

static void copy_loop(uint8_t *dst, const uint8_t *src, size_t n) {
    for (size_t i = 0; i < n; i++) dst[i] = src[i];
}

int packet_audit_decode_fixed(const uint8_t *data, size_t len) {
    if (data == 0 || len < 12) return -1;
    if (!(data[0] == 'P' && data[1] == 'A' && data[2] == 'U' && data[3] == 'D')) return -2;

    uint8_t version = data[4];
    uint8_t msg_type = data[5];
    uint8_t flags = data[6];
    uint8_t header_len = data[7];
    uint16_t payload_len = rd16(&data[8]);
    uint8_t name_len = data[10];
    uint8_t route_count = data[11];

    if (version != 1) return -3;
    if (header_len < 12 || header_len > len) return -4;

    int score = checksum8_bounded(data, header_len);

    if ((flags & 0x01u) != 0) {
        char name[16];
        if ((size_t)12 + name_len > len) return -5;
        if (name_len >= sizeof(name)) return -9;
        for (size_t i = 0; i < (size_t)name_len; i++) name[i] = (char)data[12 + i];
        name[name_len] = '\0';
        score += name[0];
    }

    if (msg_type == 0x02 && (flags & 0x02u) != 0) {
        uint8_t payload[64];
        if (!bytes_available(header_len, payload_len, len)) return -6;
        if (payload_len > sizeof(payload)) return -13;
        copy_loop(payload, data + header_len, payload_len);
        score += payload_len > 0 ? payload[0] : 0;
    }

    if (msg_type == 0x03) {
        uint8_t route_table[16];
        if (route_count > 4) return -10;
        if ((size_t)12 + route_count > len) return -11;
        for (size_t i = 0; i < sizeof(route_table); i++) route_table[i] = 0;
        for (uint8_t i = 0; i < route_count; i++) route_table[(size_t)i * 4u] = data[12 + i];
        score += route_table[0];
    }

    session_t session;
    session.state = 0x13572468u;
    session.last_type = msg_type;
    session.active = 1;

    if (msg_type == 0x42 && (flags & 0x80u) != 0) {
        uint32_t saved = session.state;
        session.active = 0;
        score += (int)(saved & 0xffu);
        return score;
    }

    if (msg_type == 0xff && payload_len == 0) return -12;

    return score & 0x7fffffff;
}
