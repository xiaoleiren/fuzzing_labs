#include "packet_decoder.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t state;
    uint8_t last_type;
    uint8_t active;
} session_t;

typedef struct {
    uint8_t version;
    uint8_t msg_type;
    uint8_t flags;
    uint8_t header_len;
    uint16_t payload_len;
    uint8_t name_len;
    uint8_t route_count;
} packet_header_t;

static uint16_t rd16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static int checksum8(const uint8_t *p, size_t n) {
    unsigned s = 0;
    for (size_t i = 0; i < n; i++) s = (s + p[i]) & 0xffu;
    return (int)s;
}

static int has_prefix(const uint8_t *data, size_t len) {
    return len >= 4 && memcmp(data, "PAUD", 4) == 0;
}

static packet_header_t parse_header(const uint8_t *data) {
    packet_header_t h;
    h.version = data[4];
    h.msg_type = data[5];
    h.flags = data[6];
    h.header_len = data[7];
    h.payload_len = rd16(&data[8]);
    h.name_len = data[10];
    h.route_count = data[11];
    return h;
}

static int valid_header_boundary(packet_header_t h, size_t len) {
    return h.version == 1 && h.header_len >= 12 && h.header_len <= len;
}

static int bytes_available(size_t off, size_t need, size_t len) {
    return off <= len && need <= len - off;
}

static int add_flag_score(int score, uint8_t flags) {
    if ((flags & 0x08u) != 0) score += 3;
    if ((flags & 0x10u) != 0) score += 5;
    if ((flags & 0x20u) != 0) score += 7;
    return score;
}

static int payload_checksum_if_present(const uint8_t *data,
                                       size_t len,
                                       packet_header_t h) {
    if (h.payload_len == 0) return 0;
    if (!bytes_available(h.header_len, h.payload_len, len)) return 0;
    return checksum8(data + h.header_len, h.payload_len);
}

static int benign_status_for_type(uint8_t msg_type) {
    switch (msg_type & 0x0fu) {
    case 0: return 10;
    case 1: return 11;
    case 2: return 12;
    case 3: return 13;
    default: return 1;
    }
}

/*
 * Deliberately vulnerable packet decoder used for teaching.
 * Packet layout:
 *   0..3   magic "PAUD"
 *   4      version, must be 1
 *   5      message type
 *   6      flags
 *   7      header length
 *   8..9   payload length, little endian
 *   10     name length
 *   11     route count
 *   12..   optional name/routes/payload depending on header_len
 *
 * Seeded bug families:
 *   B1 stack overflow in name copy
 *   B2 heap overflow in payload copy
 *   B3 integer truncation causing route table out-of-bounds write
 *   B4 use-after-free in state transition
 *   B5 null pointer dereference on malformed control packet
 *
 * The function intentionally mixes ordinary parser bookkeeping with bugs so
 * students must distinguish symptoms, triggers, and root causes.
 */
int packet_audit_decode(const uint8_t *data, size_t len) {
    if (data == NULL || len < 12) return -1;
    if (!has_prefix(data, len)) return -2;

    packet_header_t h = parse_header(data);
    if (!valid_header_boundary(h, len)) return -4;

    int score = checksum8(data, h.header_len);
    score = add_flag_score(score, h.flags);
    score += benign_status_for_type(h.msg_type);
    score += payload_checksum_if_present(data, len, h);

    if ((h.flags & 0x01u) != 0) {
        char name[16];
        if ((size_t)12 + h.name_len > len) return -5;
        /* B1: name_len is attacker-controlled and may exceed sizeof(name). */
        memcpy(name, data + 12, h.name_len);
        name[h.name_len] = '\0';
        score += name[0];
    }

    if (h.msg_type == 0x02 && (h.flags & 0x02u) != 0) {
        if ((size_t)h.header_len + h.payload_len + 8 > len) return -6;
        uint8_t *payload = (uint8_t *)malloc(h.payload_len == 0 ? 1 : h.payload_len);
        if (payload == NULL) return -7;
        /* B2: destination allocation is payload_len but copy uses payload_len+8. */
        memcpy(payload, data + h.header_len, (size_t)h.payload_len + 8);
        score += payload[0];
        free(payload);
    }

    if (h.msg_type == 0x03) {
        uint8_t needed = (uint8_t)(h.route_count * 4u);
        uint8_t route_table[16];
        memset(route_table, 0, sizeof(route_table));
        if (needed <= sizeof(route_table) && (size_t)12 + h.route_count <= len) {
            for (uint8_t i = 0; i < h.route_count; i++) {
                /* B3: needed truncates to 8 bits; loop writes beyond route_table. */
                route_table[(size_t)i * 4u] = data[12 + i];
            }
            score += route_table[0];
        }
    }

    session_t *session = (session_t *)malloc(sizeof(session_t));
    if (session == NULL) return -8;
    session->state = 0x13572468u;
    session->last_type = h.msg_type;
    session->active = 1;

    if (h.msg_type == 0x42 && (h.flags & 0x80u) != 0) {
        free(session);
        /* B4: use after free in a state-transition fast path. */
        score += (int)(session->state & 0xffu);
        return score;
    }

    if (h.msg_type == 0xff && h.payload_len == 0) {
        const uint8_t *payload = NULL;
        free(session);
        /* B5: malformed control packet creates null payload but still reads it. */
        return payload[0];
    }

    free(session);
    return score & 0x7fffffff;
}
