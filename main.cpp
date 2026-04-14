#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <iostream>

using namespace std;

void error_message(string str) {
    write(2, str.c_str(), str.length());
    exit(1);
}

int main(int ac, char **av) {
    
    int port = 0;
    
    if (ac != 3)
        error_message("Wronge arguments: <programName> <host> <port>");

    for (size_t i = 0; i < strlen(av[2]); i++) {
        if (isdigit(av[2][i]))
            continue;
        error_message("The port should be only numbers!");
    }
    port = atoi(av[2]);
    if (port < 1 || port > 65535)
        error_message("The range of valid ports is from 1 to 65535 included");
    
    


    return 0;
}