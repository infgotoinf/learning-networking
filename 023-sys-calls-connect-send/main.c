// https://beej.us/guide/bgnet/html/split/system-calls-or-bust.html
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

// int connect(int sockfd, struct sockaddr *serv_addr, int addrlen);
// int send(int sockfd, const void *msg, int len, int flags);

#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        fprintf(stderr, "Usage: main DOMAIN PORT\n");
        return 1;
    }

    struct addrinfo hints, *res;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    int status;
    if ((status = getaddrinfo(argv[1], argv[2], &hints, &res)) != 0)
    {
         fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
         return 2;
    }

    int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sockfd == -1)
    {
         fprintf(stderr, "Couldn't create socket\n");
         return 3;
    }

    if (connect(sockfd, res->ai_addr, res->ai_addrlen) == -1)
    {
         fprintf(stderr, "Couldn't connect\n");
         return 4;
    }

    char *msg = "Hi!";
    int len = strlen(msg);
    int bytes_sent = send(sockfd, msg, len, 0);
    if (bytes_sent == -1)
    {
         fprintf(stderr, "Couldn't send\n");
         return 5;
    }
    // You can use sendto with UDP if don't want to connect
    // int sendto(int sockfd, const void *msg, int len, unsigned int flags,
    //            const struct sockaddr *to, socklen_t tolen);

    close(sockfd);

    char hostname[INET6_ADDRSTRLEN];
    if (gethostname(hostname, INET6_ADDRSTRLEN))
    {
         fprintf(stderr, "Couldn't get hostname\n");
         return 6;
    }
    printf("Sent message from %s: %s\n", hostname, msg);

    return 0;
}
