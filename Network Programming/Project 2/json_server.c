// Project 2 - Network Programming
// Avillan, J
// json_server.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 5050
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    char file_name[100];
    char file_size[50];
    char file_type[50];
    char date_created[50];
    char description[200];

    /* Create UDP socket */
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    /* Allow address reuse  */
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    /* Bind socket */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("JSON Server listening on port %d...\n", SERVER_PORT);

    /* Server loop */
    while (1) {
        int len = recvfrom(
            sockfd,
            buffer,
            BUFFER_SIZE - 1,
            0,
            (struct sockaddr *)&client_addr,
            &client_len
        );

        if (len < 0) {
            perror("recvfrom");
            continue;
        }

        buffer[len] = '\0';

        int parsed = sscanf(
            buffer,
            "{"
            "\"File_Name\":\"%99[^\"]\","
            "\"File_Size\":\"%49[^\"]\","
            "\"File_Type\":\"%49[^\"]\","
            "\"Date_Created\":\"%49[^\"]\","
            "\"Description\":\"%199[^\"]\""
            "}",
            file_name,
            file_size,
            file_type,
            date_created,
            description
        );

        if (parsed != 5) {
            printf("\nInvalid JSON format received.\n");
            continue;
        }

        printf("\nParsed JSON data:\n");
        printf("File_Name: \"%s\"\n", file_name);
        printf("File_Size: %s\n", file_size);
        printf("File_Type: \"%s\"\n", file_type);
        printf("Date_Created: \"%s\"\n", date_created);
        printf("Description: \"%s\"\n", description);
    }

    close(sockfd);
    return 0;
}
