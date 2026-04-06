#ifndef MQTT_H
#define MQTT_H


#define MQTT_HEADER_LENGTH 2
#define MQTT_ACK_LEN 4  


#define MQTT_CONNECT_BYTE       0x10
#define MQTT_CONNACK_BYTE       0x20
#define MQTT_PUBLISH_BYTE       0x30
#define MQTT_PUBACK_BYTE        0x40
#define MQTT_PUBREC_BYTE        0x50
#define MQTT_PUBREL_BYTE        0x60  
#define MQTT_PUBCOMP_BYTE       0x70
#define MQTT_SUBSCRIBE_BYTE     0x80
#define MQTT_SUBACK_BYTE        0x90
#define MQTT_UNSUBSCRIBE_BYTE   0xA0
#define MQTT_UNSUBACK_BYTE      0xB0 
#define MQTT_PINGREQ_BYTE       0xC0
#define MQTT_PINGRESP_BYTE      0xD0
#define MQTT_DISCONNECT_BYTE    0XE0



enum packet_type {
    CONNECT = 1,
    CONNACK = 2,
    PUBLISH = 3,
    PUBACK = 4,
    PUBREC = 5,
    PUBREL = 6,
    PUBCOMP = 7,
    SUBSCRIBE = 8,
    SUBACK = 9,
    UNSUBSCRIBE = 10,
    UNSUBSCRIBE_ACK = 11,
    PINGREQ = 12,
    PINGRESP = 13,
    DISCONNECT = 14
};



enum qos_level {
    AT_MOST_ONCE = 0,
    
}











#endif // MQTT_H