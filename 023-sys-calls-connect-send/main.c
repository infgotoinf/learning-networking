// https://beej.us/guide/bgnet/html/split/system-calls-or-bust.html
#include <sys/types.h>
#include <sys/socket.h>

// int connect(int sockfd, struct sockaddr *serv_addr, int addrlen);
// int send(int sockfd, const void *msg, int len, int flags);

#include <netdb.h>
#include <stdio.h>
#include <string.h>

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
    // hints.ai_flags = AI_PASSIVE;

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

    return 0;
}
