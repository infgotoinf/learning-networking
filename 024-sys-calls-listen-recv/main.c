// https://beej.us/guide/bgnet/html/split/system-calls-or-bust.html
#include <sys/types.h>
#include <sys/socket.h>

// int listen(int sockfd, int backlog);
// int accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen);

#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>


// Number of max connections
#define LISTEN_BACKLOG 10
#define BUF_SIZE 100

int main(void)
{
    struct addrinfo hints, *res;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    int status;
    if ((status = getaddrinfo(NULL, "3490", &hints, &res)) != 0)
    {
         fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
         return 1;
    }

    int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sockfd == -1)
    {
         fprintf(stderr, "Couldn't create socket\n");
         return 2;
    }

    if (bind(sockfd, res->ai_addr, res->ai_addrlen))
    {
         fprintf(stderr, "Couldn't bind\n");
         return 3;
    }

    if (listen(sockfd, LISTEN_BACKLOG) == -1)
    {
        fprintf(stderr, "Couldn't listen\n");
        return 4;
    }

    struct addrinfo client_addr;
    unsigned client_addr_size = sizeof client_addr;
    int client_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_size);
    if (client_fd == -1)
    {
         fprintf(stderr, "Couldn't create client socket\n");
         return 5;
    }

    char msg[BUF_SIZE];
    int bytes_recv = recv(client_fd, (void *)msg, BUF_SIZE, 0);
    if (bytes_recv == -1)
    {
         fprintf(stderr, "Couldn't recv\n");
         return 6;
    }
    // You can use recvfrom with UDP if don't want to connect
    // int recvfrom(int sockfd, void *buf, int len, unsigned int flags,
    //              struct sockaddr *from, int *fromlen);


    if (getpeername(client_fd, (struct sockaddr *)&client_addr, &client_addr_size) == -1) {
        perror("getpeername");
        return 7;
    }

    void *addr;
    // if (client_addr.ai_family == AF_INET) { // IPv4
        addr = &(((struct sockaddr_in *)&client_addr)->sin_addr);
    // } else { // IPv6
    //     addr = &(((struct sockaddr_in6 *)&client_addr)->sin6_addr);
    // }

    char ipstr[INET6_ADDRSTRLEN];
    inet_ntop(AF_INET, addr, ipstr, sizeof ipstr);
    printf("Message recieved from %s: %s\n", ipstr, msg);

    close(sockfd);
    close(client_fd);
    // or
    // int shutdown(int sockfd, int how);
    // 0 Further receives are disallowed
    // 1 Further sends are disallowed
    // 2 Further sends and receives are disallowed (like close())

    return 0;
}
