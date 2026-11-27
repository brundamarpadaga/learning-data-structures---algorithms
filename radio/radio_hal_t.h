#ifndef RADIO_HAL_H
#define RADIO_HAL_H

#include<stdint.h>

typedef struct radio_hal{
    void (*init)();
    void (*set_channel) (uint8_t channel);
    void (*transmit) (const uint8_t *data, uint8_t len);
    uint8_t (*receive)(uint8_t *buf, uint8_t max_len);
} radio_hal_t;

// init → set_channel → transmit.
void send_packet(const radio_hal_t *hal, uint8_t ch, const uint8_t *data, uint8_t len); 




#endif