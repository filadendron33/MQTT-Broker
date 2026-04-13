

#include <stdlib.h>
#include <string.h>
#include "mqtt.h"
#include "pack.h"



//unpacking
static size_t unpack_mqtt_connect(const unsigned char *, union mqtt_header *, union mqtt_packet *);
static size_t unpack_mqtt_publish(const unsigned char *, union mqtt_header *, union mqtt_packet *);
static size_t unpack_mqtt_subscribe(const unsigned char *, union mqtt_header *, union mqtt_packet *);
static size_t unpack_mqtt_unsubsribe(const unsigned char *, union mqtt_header *, union mqtt_packet *);
static size_t unpack_mqtt_ack(const unsigned char *, union mqtt_header *, union mqtt_packet *);

//packing
static unsigned char *pack_mqtt_header (const union mqtt_header *);
static unsigned char *pack_mqtt_ack (const union mqtt_packet *);
static unsigned char *pack_mqtt_connack (const union mqtt_packet *);
static unsigned char *pack_mqtt_suback (const union mqtt_packet *);
static unsigned char *pack_mqtt_publish (const union mqtt_packet *);


/*MQTT v3.1.1.standard, remaining length field on the fixed header can be 1-4 bytes*/

static const int MAX_LEN_BYTES = 4;


int mqtt_encode_length(unsigned char *buf, size_t len){
    int bytes = 0;
    do {
        if (bytes + 1 > MAX_LEN_BYTES){
            return bytes;
        }
        //encode the last 7 bits 
        short d = len % 128;

        //shift the length by 7 bits to get the next 7 bits
        len /= 128;

        //set the continuation bit if there are more bytes to encode, 8 bit is the continuation bit
        if (len > 0 ){
            d |= 128;
        }
            
        buf[bytes++] = d;
    }while (len > 0);

    return bytes;
}
