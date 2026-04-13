#include <string.h>
#include <stdlib.h>
#include <winsock2.h>
#include "pack.h"



//Reading data
uint8_t unpack_u8 (const uint8_t **buff){

    uint8_t val = **buff;
    (*buff)++;
    return val;

}

uint16_t unpack_u16(const uint8_t **buff){
    uint16_t val ;
    memcpy(&val, *buff, sizeof(uint16_t));
    (*buff) += sizeof(uint16_t);
    return htohs(val);
}

uint32_t unpack_u32(const uint8_t **buff){
    uint32_t val;
    memcpy(&val, *buff, sizeof(uint32_t));
    (*buff) += sizeof(uint32_t);
    return htonl(val);
}


uint8_t *unpack_bytes(const uint8_t **buff, size_t len, uint8_t *dest){
    memcpy(dest, *buff, len);
    (*buff) += len;
    return dest;
}

//Unpacking a string prefixed by its length as a uint16_t value
uint16_t *unpack_string16(uint8_t **buff, uint8_t **dest){
    uint16_t len = unpack_u16(buff);
    *dest = (uint8_t *)malloc(len + 1);
    unpack_bytes(buff, len, *dest);
    (*dest)[len] = '\0';
    return *dest;
}

//write data

void pack_u8 (uint8_t **buff, uint8_t val){
    **buff = val;
    (*buff) += sizeof(uint8_t);
}

void pack_u16(uint8_t **buff, uint16_t val){
    //convert to network byte order
    uint16_t net_val = htons(val);
    memcpy(*buff, &net_val, sizeof(uint16_t));
    (*buff) += sizeof(uint16_t);
}

void pack_u32(uint8_t **buff, uint32_t val){
    //convert to network byte order 
    uint32_t net_val = htonl(val);
    memcpy(*buff, &net_val, sizeof(uint32_t));
    (*buff) += sizeof(uint32_t);
}

void pack_bytes(uint8_t ** buff, uint8_t *data){
    size_t len = strlen((char *)data);
    memcpy(*buff, data, len);
    (*buff) += len;
}