#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <iostream>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cctype>

using namespace std;

void error_message(string str) {
    write(2, str.c_str(), str.length());
    write(2, "\n", 1);
    exit(1);
}

int main(int ac, char **av) {
    
    long port = 0;
    
    if (ac != 3)
        error_message("Wronge arguments: <programName> <host> <port>");

    for (size_t i = 0; i < strlen(av[2]); i++) {
        if (isdigit(av[2][i]))
            continue;
        error_message("The port should be only numbers!");
    }
    port = atol(av[2]); // change this later to strtol() since it's better for error handling
    if (port < 1 || port > 65535)
        error_message("The range of valid ports is from 1 to 65535 included");
    
    struct addrinfo hints;
    struct addrinfo *result = NULL;
    int rc;

    bzero(&hints, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    rc = getaddrinfo(av[1], av[2], &hints, &result);
    if (rc != 0)
        error_message(gai_strerror(rc));
    else {
        printf("Host resolved successfully\n");
        freeaddrinfo(result);
    }


    return 0;
}