#ifndef DNS_H
#define DNS_H
#include <bits/stdc++.h>
using namespace std;

typedef struct packet
{
    uint16_t id;
    bool qr;
    uint8_t opcode;
    bool rd;
    uint8_t rcode;
    uint16_t qn;
    uint16_t an;
    uint16_t ns;
    uint16_t ar;
    string name;
    uint16_t qtype;
    uint16_t qclass;
}packet;

int parse(uint8_t *buf, int n, uint8_t *ans);
void print_dns(packet p);
void build_reply(packet p, uint8_t *buf, int n, uint8_t *ans);

#endif