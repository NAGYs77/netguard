#include <string.h>
#include "decoders.h"


static const size_t ETHERNET_HEADER_LEN = 14;
static const size_t IPV4_HEADER_MIN_LEN = 20;


// ici le parseur d'ipv4 a besoin d'un buffer contenant le frame ethernet complet, sa taille et un pointeur vers une structure parsed_ipv4_t pour stocker les informations extraites.
bool parse_ethernet_ipv4(const uint8_t *buf,size_t len, parsed_ipv4_t *out){
if (buf==NULL || out==NULL || len < ETHERNET_HEADER_LEN + IPV4_HEADER_MIN_LEN) {
    return false;
    
}

uint16_t ethertype_net  = 0;
memcpy(&ethertype_net, buf + 12, sizeof(ethertype_net));
    if (ntohs(ethertype_net) != 0x0800) {
    return false;
}
const uint8_t *ip = buf + ETHERNET_HEADER_LEN;
size_t rem = len - ETHERNET_HEADER_LEN;

size_t ihl = ip[0] & 0x0F;
if (ihl < 5) {
    return false;
};

size_t ip_len = ihl * 4;
if (rem < ip_len) {
    return false;
}

  
   out->protocol = ip[9];
    out->ip_header_len = ip_len;
    memcpy(&out->src_ip_net, ip + 12, sizeof(out->src_ip_net));
    memcpy(&out->dst_ip_net, ip + 16, sizeof(out->dst_ip_net));
    out->payload = ip + ip_len;
    return true;
}


// pour l'udp, on a besoin de l'ipv4 et de la taille totale du frame ethernet pour calculer la taille du playload de l'application.

bool parse_udp(const parsed_ipv4_t *ipv4, size_t total_frame_len, parsed_udp_t *out)
{
    if (ipv4 == NULL || out == NULL || ipv4->payload == NULL) {
        return false;
    }

    if (ipv4->protocol != 17) {
        return false;
    }

    size_t prefix_len = ETHERNET_HEADER_LEN + ipv4->ip_header_len;
    if (total_frame_len < prefix_len + 8) {
        return false;
    }

    size_t avail = total_frame_len - prefix_len;

    uint16_t src_port_net = 0;
    uint16_t dst_port_net = 0;
    uint16_t udp_len_net = 0;

    memcpy(&src_port_net, ipv4->payload + 0, sizeof(src_port_net));
    memcpy(&dst_port_net, ipv4->payload + 2, sizeof(dst_port_net));
    memcpy(&udp_len_net, ipv4->payload + 4, sizeof(udp_len_net));

    uint16_t udp_len = ntohs(udp_len_net);
    if (udp_len < 8 || (size_t)udp_len > avail) {
        return false;
    }

    out->src_port = ntohs(src_port_net);
    out->dst_port = ntohs(dst_port_net);
    out->udp_len = udp_len;
    out->app_payload = ipv4->payload + 8;
    out->app_payload_len = (size_t)udp_len - 8;

    return true;
}


//pour le parseur de DNS, on a besoin du payload de l'application UDP et de sa taille pour extraire le nom de domaine de la requête DNS.
bool parse_dns_query_name(const uint8_t *app_payload, size_t app_payload_len,
                          char *out_domain, size_t out_cap)
{
    if (app_payload == NULL || out_domain == NULL || out_cap < 2 || app_payload_len <= 12) {
        return false;
    }

    size_t offset = 12;
    size_t domain_len = 0;
    bool found_terminator = false;

    while (offset < app_payload_len) {
        uint8_t label_len = app_payload[offset];
        if (label_len == 0) {
            found_terminator = true;
            break;
        }
        if (label_len > 63 || offset + 1 + (size_t)label_len > app_payload_len) {
            return false;
        }
        if (domain_len + (size_t)label_len + 2 > out_cap) {
            return false;
        }

        memcpy(out_domain + domain_len, app_payload + offset + 1, label_len);
        domain_len += label_len;
        out_domain[domain_len++] = '.';
        offset += 1 + (size_t)label_len;
    }

    if (!found_terminator || domain_len == 0) {
        out_domain[0] = '\0';
        return false;
    }

    out_domain[domain_len - 1] = '\0';
    return true;
}



