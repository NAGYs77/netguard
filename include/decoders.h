#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <netinet/in.h>




typedef struct{
    uint32_t src_ip_net;
    uint32_t dst_ip_net;
    uint8_t protocol;
    size_t ip_header_len;
    const uint8_t *payload;
    
}parsed_ipv4_t;

bool parse_ethernet_ipv4(const uint8_t *buf,size_t len, parsed_ipv4_t *out);


typedef struct{
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t udp_len;
    size_t app_payload_len;
    const uint8_t *app_payload;

}parsed_udp_t;

bool parse_udp(const parsed_ipv4_t *ipv4, size_t total_frame_len, parsed_udp_t *out);

typedef struct {
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t udp_len;
    size_t app_payload_len;
    const uint8_t *app_payload;

}parsed_dns_t;

bool parse_dns_query_name(const uint8_t *app_payload, size_t app_payload_len, char *out_domain, size_t out_cap);







