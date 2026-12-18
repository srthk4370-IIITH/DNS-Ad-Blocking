#ifndef CONFIG_H
#define CONFIG_H
#include <bits/stdc++.h>
using namespace std;
#include <sys/socket.h>
#include <pthread.h>
#include <netinet/in.h>

extern uint16_t PORT;
extern string UPSTREAM_ADDRESS;
extern int listener_fd;

typedef struct dns_message
{
    uint8_t buffer[1024];
    int n;
    uint8_t ans[4096];
    struct sockaddr_in client{};
} dns_message;

extern pthread_mutex_t m;

#endif 