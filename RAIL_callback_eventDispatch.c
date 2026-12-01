#include <stdint.h>
#include <stdio.h>

/* Events as bitmask — multiple can fire at once */
#define EVENT_RX_DONE    (1U << 0)
#define EVENT_TX_DONE    (1U << 1)
#define EVENT_CRC_ERROR  (1U << 2)
#define EVENT_TIMEOUT    (1U << 3)

typedef void (*event_cb_t)(uint32_t events); // function pointer

typedef struct {
    event_cb_t cb;
    uint32_t   mask;   /* which events this listener cares about */
} listener_t;

#define MAX_LISTENERS 8

typedef struct {
    listener_t listeners[MAX_LISTENERS];
    int        count;
} event_bus_t;

/* Register a callback for a specific set of events */
void event_subscribe(event_bus_t *bus, event_cb_t cb, uint32_t mask) {
    if( bus->count == MAX_LISTENERS){
        printf(" event could not be subscribed \n");
        return;
    }
    bus->listeners[bus->count].cb = cb;
    bus->listeners[bus->count].mask = mask; 
    bus->count++;
}

void event_unsubscribe(event_bus_t* bus, uint32_t mask){
    int event_index = -1;
    for (int i = 0; i < bus->count; i++){
        if(bus->listeners[i].mask == mask){
            event_index = i; 
            break;
        }
    }
    if( event_index == -1){
        printf( "WARNING: did not find the event listener with mask: %d \n", mask );
        return;
    }
    else{
        printf( "listener[%d] unsubscribed \n", event_index);
        for( int j = event_index; j < bus->count-1; j++){
            bus->listeners[j] = bus->listeners[j+1];
        }
        bus->count--;
    }
}

/* Fire events — call every listener whose mask overlaps with events */
void event_fire(event_bus_t *bus, uint32_t events) {
    for( int i = 0; i < bus->count ; i++){
        if( events & bus->listeners[i].mask  ){
            bus->listeners[i].cb(events & bus->listeners[i].mask);
        }
    }
}

/* --- test handlers --- */
void on_rx(uint32_t events) {
    printf("RX handler fired\n");
}
void on_tx(uint32_t events) {
    printf("TX handler fired\n");
}
void on_error(uint32_t events) {
    printf("Error handler fired, events=0x%02X\n", events);
}

void print_listeners(event_bus_t* bus){
    for(int i = 0; i < bus->count; i++){
        printf( "listener[%d]: Mask = %08x ", i, bus->listeners[i].mask);
    }
    printf("\n");
}

int main() {
    event_bus_t bus = {0};

    event_subscribe(&bus, on_rx,    EVENT_RX_DONE);
    event_subscribe(&bus, on_tx,    EVENT_TX_DONE);
    event_subscribe(&bus, on_error, EVENT_CRC_ERROR | EVENT_TIMEOUT);


    print_listeners(&bus);
    printf("--- firing RX_DONE ---\n");
    event_fire(&bus, EVENT_RX_DONE);

    printf("--- firing CRC_ERROR | TIMEOUT ---\n");
    event_fire(&bus, EVENT_CRC_ERROR | EVENT_TIMEOUT);

    printf("--- firing TX_DONE | CRC_ERROR ---\n");
    event_fire(&bus, EVENT_TX_DONE | EVENT_CRC_ERROR);

    event_unsubscribe(&bus, EVENT_CRC_ERROR);
    print_listeners(&bus);


}
