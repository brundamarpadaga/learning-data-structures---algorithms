/* Expected output:


Proto: PROTO_A, len: 6, bytes: AA 03 01 02 03 55
Proto: PROTO_B, len: 5, bytes: BB 01 02 03 BB

*/

#include"packet_framer.h"
#include <string.h>
#include <stdio.h>
#include<assert.h>


/* Protocol A: writes wrapped payload as [0xAA][len][payload][0x55] into *out.   */
void proto_a_frame(const uint8_t *payload, uint8_t len, frame_t *out) {
    
    out->buf[0] = 0xAA;
    out->buf[1] = len;
    int index = 0;
    while(index < len){
        out->buf[index+2] = payload[index];
        index++;
    }
    out->buf[index + 2] = 0x55;
    out->len = len + 3;

}


void proto_a_deframe(const frame_t *in, uint8_t *payload, uint8_t *len) {
    assert( in->buf[0] == 0xAA);
    *len = in->len - 3;
    memcpy( payload, in->buf + 2, *len);

    
}

/* Protocol B: wraps payload as [0xBB][payload][0xBB] no length byte */
void proto_b_frame(const uint8_t *payload, uint8_t len, frame_t *out) {
    out->buf[0] = 0xBB;
    
    int index = 0;
    while(index < len){
        out->buf[index+1] = payload[index];
        index++;
    }
    out->buf[index + 1] = 0xBB;
    out->len = len+2;
    
}

void proto_b_deframe(const frame_t *in, uint8_t *payload, uint8_t *len) {
    /* TODO */
}

/* Protocol table — no if/switch allowed below this line */
protocol_ops_t protocols[2];



/* Single API that works for any protocol */
void frame_packet(int proto_id, const uint8_t *payload, uint8_t len, frame_t *out) {
    protocols[proto_id].frame(payload, len, out);
}


void deframe_packet(int proto_id, const frame_t *in, uint8_t* payload, uint8_t *len) {
    protocols[proto_id].deframe(in, payload, len);
}

int main() {
    uint8_t payload[] = {0x01, 0x02, 0x03};
    uint8_t plen = 3;
    uint8_t out_buf[32];

    protocols[0] = (protocol_ops_t){ proto_a_frame, proto_a_deframe, "Proto_A"};
    protocols[1] = (protocol_ops_t) { proto_b_frame, proto_b_deframe, "Proto_B"};
    frame_t f = { out_buf, 0 };

    frame_packet(0, payload, plen, &f);   // proto A
    printf("Proto: %s, len: %d, bytes: ", protocols[0].name, f.len);
    for (int i = 0; i < f.len; i++) printf("%02X ", out_buf[i]);
    printf("\n");

    uint8_t deframed_payload[32];
    uint8_t deframed_len;
    deframe_packet(0 , &f, deframed_payload, &deframed_len);

    printf(" deframed packet data: ");
    for( int i = 0; i < deframed_len; i ++) { 
        printf ("%d ", deframed_payload[i]);
    }
    printf(" \n" );

    f.len = 0;
    frame_packet(1, payload, plen, &f);   // proto B
    printf("Proto: %s, len: %d, bytes: ", protocols[1].name, f.len);
    for (int i = 0; i < f.len; i++) printf("%02X ", out_buf[i]);
    printf("\n");


}