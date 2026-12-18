#include <bits/stdc++.h>
#include <sys/socket.h>
#include "config.h"
#include "dns.h"

using namespace std;
#include "sender.h"

void* sender(void* arg)
{
    unique_ptr<dns_message> msg(static_cast<dns_message*>(arg));
    int count = parse(msg->buffer, msg->n, msg->ans);
    if(count < 0)
    {
        perror("Wrong");
        return nullptr;
    }
    pthread_mutex_lock(&m);
    int sent = sendto(listener_fd, msg->ans, count, 0, (sockaddr*)&msg->client, sizeof(msg->client));
    if(sent < 0)   
    {
        perror("Sent");
        pthread_mutex_unlock(&m);
        return nullptr;
    }
    pthread_mutex_unlock(&m);
    return nullptr;
}