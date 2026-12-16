#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int upstream(uint8_t *buf, int n, uint8_t *ans)
{
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(sockfd < 0)
    {
        perror("Socket");
        return -1;
    }
    struct sockaddr_in serveraddr{};
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    
    struct sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(53);
    inet_pton(AF_INET, "1.1.1.1", &dest.sin_addr);

    socklen_t dl = sizeof(dest);
    int sent = sendto(sockfd, buf, n, 0, (sockaddr *)&dest, dl);
    if(sent<0)
    {
        perror("Upstream send");
        close(sockfd);
        return -1;
    }

    int r = recvfrom(sockfd, ans, 4096, 0,(sockaddr *)&dest, &dl);
    if(r < 0)
    {
        perror("Receive");
    }
    close(sockfd);

    return r;
}