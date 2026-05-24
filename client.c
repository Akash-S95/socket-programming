#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <arpa/inet.h>

int main()
{
    int client_socket;

    char buffer[100];

    struct sockaddr_in server_addr;

    client_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;

    server_addr.sin_port = htons(8080);

    inet_pton(AF_INET,
              "127.0.0.1",
              &server_addr.sin_addr);

    connect(client_socket,
            (struct sockaddr*)&server_addr,
            sizeof(server_addr));

    send(client_socket,
         "Hello Server",
         strlen("Hello Server"),
         0);

    recv(client_socket,
         buffer,
         sizeof(buffer),
         0);

    printf("Server Reply: %s\n", buffer);

    close(client_socket);

    return 0;
}
