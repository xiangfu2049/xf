/*
    output_name:
        httpserver
    source_files:
        httpserver.c
    cc_command:
        cc httpserver.c -o httpserver -std=c23
*/

#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

void start_simple_http_server() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return;
    }
    int ret = 0;
    ret = listen(server_fd, 1024);
    if (ret == -1) {
        perror("listen");
        return;
    }
    close(server_fd);
}

int main(int argc, char** argv) {
    start_simple_http_server();
    return 0;
}
