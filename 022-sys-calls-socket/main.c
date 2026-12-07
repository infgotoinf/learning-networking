// https://beej.us/guide/bgnet/html/split/system-calls-or-bust.html
#include <sys/types.h>
#include <sys/socket.h>

// int socket(int domain, int type, int protocol);
// int bind(int sockfd, struct sockaddr *my_addr, int addrlen);

#include <netdb.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;  // Either IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM;

    int status;
    if ((status = getaddrinfo("www.example.com", "http", &hints, &res)) != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
        return 1;
    }

    if (res == NULL) {
        fprintf(stderr, "No address results\n");
        return 2;
    }

    // again, you should do error-checking on getaddrinfo(), and walk
    // the "res" linked list looking for valid entries instead of just
    // assuming the first one is good (like many of these examples do).
    // See the section on client/server for real examples.

    int s = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (s == -1)
    {
        fprintf(stderr, "Couldn't create socket\n");
        return 3;
    }
    return 0;
}
