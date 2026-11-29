/*
You have two radio chips: CHIP_A and CHIP_B.
Both support the same operations but their register-level
implementation differs.

Define a radio_hal_t struct with function pointers for:
  - init
  - set_channel (uint8_t channel)
  - transmit    (const uint8_t *data, uint8_t len)
  - receive     (uint8_t *buf, uint8_t max_len) → returns bytes received

Implement two versions:
  radio_hal_t chip_a_hal  — prints "CHIP_A: <action>"
  radio_hal_t chip_b_hal  — prints "CHIP_B: <action>"

Then implement ONE send_packet() that works for both:
  void send_packet(const radio_hal_t *hal, uint8_t ch,
                   const uint8_t *data, uint8_t len);

It should: init → set_channel → transmit.
No if/switch on chip type anywhere in send_packet.

In main, call send_packet with chip_a_hal, then chip_b_hal,
same data, different chips — output should differ only in the prefix.
*/

#include"radio_hal_t.h"
#include<stdio.h>



void chip_a_init(){
  printf("CHIP:A init  \n");
}

void chip_b_init(){
  printf("CHIP:B init  \n");
}

void chipA_set_channel (uint8_t channel){
  printf("CHIP:A set_channel  \n");
}

void chipB_set_channel (uint8_t channel){
  printf("CHIP:B set_channel  \n");
}
void chipA_transmit(const uint8_t *data, uint8_t len){
  printf("CHIP:A transmit  \n");
}

void chipB_transmit(const uint8_t *data, uint8_t len){
  printf("CHIP:B transmit  \n");
}
uint8_t chipA_receive(uint8_t *buf, uint8_t max_len){
  printf("CHIP:A receive  \n");
  return 0;
}

uint8_t chipB_receive(uint8_t *buf, uint8_t max_len){
  printf("CHIP:B receive  \n");
  return 0;
}

radio_hal_t chip_a_hal = {.init = chip_a_init, .set_channel = chipA_set_channel, .transmit = chipA_transmit, .receive = chipA_receive};
radio_hal_t chip_b_hal = {.init = chip_b_init, .set_channel = chipB_set_channel, .transmit = chipB_transmit, .receive = chipB_receive};

void send_packet(const radio_hal_t *hal, uint8_t ch, const uint8_t *data, uint8_t len){

  hal->init();
  hal->set_channel(ch);
  hal->transmit(data, len );
  
}


int main(){
  uint8_t data[10];
  uint8_t len = 10;
  for(int i = 0; i < len; i++){
    data[i] = i;
  } 

  send_packet(&chip_a_hal,1, data,len);
  send_packet(&chip_b_hal,1, data,len);
}