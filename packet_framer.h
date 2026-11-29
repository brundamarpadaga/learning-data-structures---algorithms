#ifndef P_FRAMER_H
#define P_FRAMER_H

#include <stdint.h>

typedef struct {
    uint8_t *buf;
    uint8_t  len;
} frame_t;

/* Protocol ops — one implementation per protocol */
// proto a - *frame = proto_a_frame
// proto b - *frame = proto_b_frame
typedef struct {
    void (*frame)  (const uint8_t *payload, uint8_t len, frame_t *out); // 
    void (*deframe)(const frame_t *in, uint8_t *payload, uint8_t *len);
    const char *name;
} protocol_ops_t;


void proto_a_frame(const uint8_t *payload, uint8_t len, frame_t *out);

void proto_a_deframe(const frame_t *in, uint8_t *payload, uint8_t *len) ;

/* Protocol B: wraps payload as [0xBB][payload][0xBB] no length byte */
void proto_b_frame(const uint8_t *payload, uint8_t len, frame_t *out) ;

void proto_b_deframe(const frame_t *in, uint8_t *payload, uint8_t *len) ;

/* Single API that works for any protocol */
void frame_packet(int proto_id, const uint8_t *payload, uint8_t len, frame_t *out) ;


#endif