#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "config.h"
#include "dns.h"

using namespace std;

int main()
{
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(sockfd < 0)
    {
        perror("Socket");
        return -1;
    }
    struct sockaddr_in serveraddr{};
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    //serveraddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);//INADDR_ANY;
    inet_pton(AF_INET, "10.45.144.16", &serveraddr.sin_addr);
    if(bind(sockfd, (sockaddr*)&serveraddr, sizeof(serveraddr)) < 0 )
    {
        perror("Couldn't bind");
        close(sockfd);
        return -1; 
    }
    uint8_t buffer[1024];
    struct sockaddr_in client{};
    while(true)
    {
        socklen_t l = sizeof(client);
        int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (sockaddr*)&client, &l);
        if(n < 0)
        {
            perror("Recv");
            close(sockfd);
            return -1;
        }
        uint8_t ans[4096];
        int count = parse(buffer, n, ans);
        if(count < 0)
        {
            perror("Wrong");
            continue;
        }
        int sent = sendto(sockfd, ans, count, 0, (sockaddr*)&client, l);
        if(sent < 0)
        {
            perror("Sent");
            return -1;
        }
    }
}