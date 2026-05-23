#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

#define PORT 8080

int main() {
    WSADATA wsaData;
    SOCKET server_fd = INVALID_SOCKET;
    SOCKET new_socket = INVALID_SOCKET;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    /* HTTP yanıtı */
    char *http_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n\r\n"
        "<!DOCTYPE html>"
        "<html><head><title>ITU Socket Server</title></head>"
        "<body><h1>Hello from ITU Computer Engineering Socket Server!</h1>"
        "<p>This is a minimal HTTP server written in C.</p></body></html>";

    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        fprintf(stderr, "WSAStartup failed\n");
        return 1;
    }

    server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_fd == INVALID_SOCKET) {
        fprintf(stderr, "socket failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    /* SO_REUSEADDR benzeri seçenek */
    {
        char opt = 1;
        setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    }

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == SOCKET_ERROR) {
        fprintf(stderr, "bind failed: %d\n", WSAGetLastError());
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    if (listen(server_fd, 3) == SOCKET_ERROR) {
        fprintf(stderr, "listen failed: %d\n", WSAGetLastError());
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Server is running on http://localhost:%d\n", PORT);

    while (1) {
        printf("\nWaiting for a new connection...\n");

        new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);
        if (new_socket == INVALID_SOCKET) {
            fprintf(stderr, "accept failed: %d\n", WSAGetLastError());
            continue;
        }

        char buffer[1024];
        int valread = recv(new_socket, buffer, sizeof(buffer) - 1, 0);
        if (valread == SOCKET_ERROR) {
            fprintf(stderr, "recv failed: %d\n", WSAGetLastError());
            closesocket(new_socket);
            continue;
        }
        if (valread >= (int)sizeof(buffer))
            buffer[sizeof(buffer) - 1] = '\0';
        else
            buffer[valread] = '\0';

        printf("--- Received HTTP Request ---\n%s\n", buffer);

        int to_send = (int)strlen(http_response);
        int sent_total = 0;
        while (sent_total < to_send) {
            int s = send(new_socket, http_response + sent_total, to_send - sent_total, 0);
            if (s == SOCKET_ERROR) {
                fprintf(stderr, "send failed: %d\n", WSAGetLastError());
                break;
            }
            sent_total += s;
        }

        if (sent_total == to_send) printf("HTTP Response sent successfully.\n");

        closesocket(new_socket);
    }

    closesocket(server_fd);
    WSACleanup();
    return 0;
}