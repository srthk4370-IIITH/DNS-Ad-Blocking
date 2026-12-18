#include <bits/stdc++.h>
#include "dns.h"
#include "upstream.h"
#include "blocklist.h"
using namespace std;

int parse(uint8_t *buf, int n, uint8_t *ans)
{
    packet p{};
    p.id = (buf[0] << 8) | buf[1];
    uint16_t flags = (buf[2] << 8) | buf[3];
    p.qr = flags & 0x8000;
    p.opcode = (flags >> 11) & 0xF;
    p.rd = flags & 0x0100;
    p.rcode = flags & 0x000F;

    p.qn = (buf[4] << 8) | buf[5];
    p.an = (buf[6] << 8) | buf[7];
    p.ns = (buf[8] << 8) | buf[9];
    p.ar = (buf[10] << 8) | buf[11];

    uint16_t curr = 12;
    int depth = 10;
    int pointer = 0;
    while(depth)
    {
        if(curr > n)
        {
            perror("Issue");
            //You may want to respond with ERROR to query addr
            return -1;
        }
        if((buf[curr] & 0xC0) == 0xC0)
        {
            if(!pointer)
                pointer = curr + 2;
            curr = ((buf[curr] << 8) | buf[curr+1]) & 0x3FFF;
            depth--;
            continue;
        }
        uint16_t len = buf[curr];
        if(!len)
        {
            break;
        }
        curr++;
        string b;
        b.assign(reinterpret_cast<const char*>(buf + curr), len);
        if(!p.name.empty())
        {
            p.name += ".";
        }
        p.name += b;
        curr += len;
    }
    if(!pointer)
    {
        pointer = curr+1;
    }
    p.qtype = (buf[pointer] << 8) | buf[pointer+1];
    pointer += 2;
    p.qclass = (buf[pointer] << 8) | buf[pointer+1];
    print_dns(p);
    if(blocklist.find(p.name) != blocklist.end())
    {
        cout << "HIT";
        return build_reply(p, buf, pointer+2, ans);
    }
    cout << "MISS";
    return upstream(buf, n, ans);
}

void print_dns(packet p)
{
    auto qtype_name = [](uint16_t t) -> const char* {
        switch (t) {
            case 1:  return "A";
            case 2:  return "NS";
            case 5:  return "CNAME";
            case 6:  return "SOA";
            case 12: return "PTR";
            case 15: return "MX";
            case 16: return "TXT";
            case 28: return "AAAA";
            case 33: return "SRV";
            case 41: return "OPT";
            case 64: return "SVCB";
            case 65: return "HTTPS";
            default: return "OTHER";
        }
    };

    cout << "ID: 0x" << hex << setw(4) << setfill('0') << p.id << dec << "\n"
         << "QR: " << p.qr
         << " | Opcode: " << static_cast<int>(p.opcode)
         << " | RD: " << p.rd
         << " | RCODE: " << static_cast<int>(p.rcode) << "\n"
         << "Counts -> QD: " << p.qn
         << ", AN: " << p.an
         << ", NS: " << p.ns
         << ", AR: " << p.ar << "\n"
         << "Question -> Name: " << p.name
         << " | QTYPE: " << p.qtype << " (" << qtype_name(p.qtype) << ")"
         << " | QCLASS: " << p.qclass << "\n";
}

int build_reply(packet p, uint8_t *buf, int n, uint8_t *ans)
{
    for(int x=0; x<n; x++)
    {
        ans[x] = buf[x];
    }
    ans[2] = 0x80 | (buf[2] & 0x01);
    ans[3] = 0x80;
    ans[6] = 0x00;
    ans[7] = 0x00;
    ans[8] = 0x00;
    ans[9] = 0x00;
    ans[10] = 0x00;
    ans[11] = 0x00;

    int rdlen = 0;
    if(p.qtype == 1)
    {
        rdlen = 4;
    }
    else if(p.qtype == 28)
    {
        rdlen = 16;
    }
    else
    {
        return n;
    }

    ans[7] = 0x01;
    ans[n] = 0xC0;
    ans[n+1] = 0x0C;
    ans[n+2] = static_cast<uint8_t>(p.qtype >> 8);
    ans[n+3] = static_cast<uint8_t>(p.qtype);
    ans[n+4] = static_cast<uint8_t>(p.qclass >> 8);
    ans[n+5] = static_cast<uint8_t>(p.qclass);
    ans[n+6] = 0x00;
    ans[n+7] = 0x00;
    ans[n+8] = 0x00;
    ans[n+9] = 0x3C;
    ans[n+10] = static_cast<uint8_t>(rdlen >> 8);
    ans[n+11] = static_cast<uint8_t>(rdlen);
    for(int x=0; x<rdlen; x++)
    {
        ans[n+12+x] = 0x00;
    }
    return n+12+rdlen;
}