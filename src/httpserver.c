/*
    output_name:
        httpserver
    source_files:
        httpserver.c
    cc_command:
        cc httpserver.c -o httpserver -std=c23
*/

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#ifndef _WIN32
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#else
#include <WinSock2.h>
#pragma comment(lib, "WS2_32.Lib")
#endif

typedef struct sockaddr sockaddr;
typedef struct sockaddr_in sockaddr_in;

static void start_simple_http_server() {
#ifndef _WIN32
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return;
    }
    int ret = 0;
    sockaddr_in address = {};
    address.sin_family = AF_INET;
    address.sin_port = htons(2049);
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    ret = bind(server_fd, (sockaddr*)&address, (socklen_t)sizeof(address));
    if (ret == -1) {
        close(server_fd);
        perror("bind");
        return;
    }
    ret = listen(server_fd, 1024);
    if (ret == -1) {
        close(server_fd);
        perror("listen");
        return;
    }
    close(server_fd);
#else
    int ret = 0;
    WSADATA data = {};
    ret = WSAStartup(MAKEWORD(2, 2), &data);
    if (ret != 0) {
        return;
    }
    SOCKET server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == INVALID_SOCKET) {
        int error = WSAGetLastError();
        return;
    }
    sockaddr_in address = {};
    address.sin_family = AF_INET;
    address.sin_port = htons(2049);
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    ret = bind(server_sock, (sockaddr*)&address, (int)sizeof(address));
    if (ret == SOCKET_ERROR) {
        int error = WSAGetLastError();
        closesocket(server_sock);
        return;
    }
    ret = listen(server_sock, 1024);
    if (ret == SOCKET_ERROR) {
        int error = WSAGetLastError();
        closesocket(server_sock);
        return;
    }
    ret = closesocket(server_sock);
    if (ret == SOCKET_ERROR) {
        int error = WSAGetLastError();
        return;
    }
    ret = WSACleanup();
    if (ret == SOCKET_ERROR) {
        int error = WSAGetLastError();
        return;
    }
#endif
}

int main(int argc, char** argv) {
    start_simple_http_server();
    return 0;
}
