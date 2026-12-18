#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>
#include "config.h"
#include "dns.h"
#include "sender.h"

using namespace std;

uint16_t PORT = 5353;
string UPSTREAM_ADDRESS = "";
int listener_fd = -1;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

int main()
{
    listener_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if(listener_fd < 0)
    {
        perror("Socket");
        return -1;
    }
    struct sockaddr_in serveraddr{};
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    //serveraddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);//INADDR_ANY;
    inet_pton(AF_INET, "127.0.0.2", &serveraddr.sin_addr);
    if(bind(listener_fd, (sockaddr*)&serveraddr, sizeof(serveraddr)) < 0 )
    {
        perror("Couldn't bind");
        close(listener_fd);
        return -1; 
    }
    uint8_t buffer[1024];
    struct sockaddr_in client{};
    while(true)
    {
        socklen_t l = sizeof(client);
        int n = recvfrom(listener_fd, buffer, sizeof(buffer), 0, (sockaddr*)&client, &l);
        if(n < 0)
        {
            perror("Recv");
            close(listener_fd);
            return -1;
        }
        /*uint8_t ans[4096];
        int count = parse(buffer, n, ans);
        if(count < 0)
        {
            perror("Wrong");
            continue;
        }
        int sent = sendto(listener_fd, ans, count, 0, (sockaddr*)&client, l);
        if(sent < 0)
        {
            perror("Sent");
            return -1;
        }*/
        auto msg = make_unique<dns_message>();
        memcpy(msg->buffer, buffer, n);
        msg->n = n;
        msg->client = client;
        dns_message* arg = msg.release();
        pthread_t tid;
        int rc = pthread_create(&tid, nullptr, sender, arg);
        if(rc != 0)
        {
            delete arg;
            cerr << "pthread_create: " << strerror(rc) << '\n';
            continue;
        }
        pthread_detach(tid);
    }
}