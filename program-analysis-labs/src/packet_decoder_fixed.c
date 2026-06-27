#include "packet_decoder.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t state;
    uint8_t last_type;
    uint8_t active;
} session_t;

static uint16_t rd16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static int checksum8(const uint8_t *p, size_t n) {
    unsigned s = 0;
    for (size_t i = 0; i < n; i++) s = (s + p[i]) & 0xffu;
    return (int)s;
}

int packet_audit_decode_fixed(const uint8_t *data, size_t len) {
    if (data == NULL || len < 12) return -1;
    if (memcmp(data, "PAUD", 4) != 0) return -2;

    uint8_t version = data[4];
    uint8_t msg_type = data[5];
    uint8_t flags = data[6];
    uint8_t header_len = data[7];
    uint16_t payload_len = rd16(&data[8]);
    uint8_t name_len = data[10];
    uint8_t route_count = data[11];

    if (version != 1) return -3;
    if (header_len < 12 || header_len > len) return -4;

    int score = checksum8(data, header_len);

    if ((flags & 0x01u) != 0) {
        char name[16];
        if ((size_t)12 + name_len > len) return -5;
        if (name_len >= sizeof(name)) return -9;
        memcpy(name, data + 12, name_len);
        name[name_len] = '\0';
        score += name[0];
    }

    if (msg_type == 0x02 && (flags & 0x02u) != 0) {
        if ((size_t)header_len + payload_len > len) return -6;
        uint8_t *payload = (uint8_t *)malloc(payload_len == 0 ? 1 : payload_len);
        if (payload == NULL) return -7;
        if (payload_len > 0) memcpy(payload, data + header_len, payload_len);
        score += payload_len > 0 ? payload[0] : 0;
        free(payload);
    }

    if (msg_type == 0x03) {
        if (route_count > 4) return -10;
        if ((size_t)12 + route_count > len) return -11;
        uint8_t route_table[16];
        memset(route_table, 0, sizeof(route_table));
        for (uint8_t i = 0; i < route_count; i++) {
            route_table[(size_t)i * 4u] = data[12 + i];
        }
        score += route_table[0];
    }

    session_t *session = (session_t *)malloc(sizeof(session_t));
    if (session == NULL) return -8;
    session->state = 0x13572468u;
    session->last_type = msg_type;
    session->active = 1;

    if (msg_type == 0x42 && (flags & 0x80u) != 0) {
        uint32_t saved = session->state;
        free(session);
        score += (int)(saved & 0xffu);
        return score;
    }

    if (msg_type == 0xff && payload_len == 0) {
        free(session);
        return -12;
    }

    free(session);
    return score & 0x7fffffff;
}
