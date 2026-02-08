// Project 2 - Network Programming
// Avillan, J
// json_client.c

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
    struct sockaddr_in server_addr;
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

    /* Server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    /* Get user input */
    printf("Enter File Name:\n");
    fgets(file_name, sizeof(file_name), stdin);
    file_name[strcspn(file_name, "\n")] = 0;

    printf("Enter File Size:\n");
    fgets(file_size, sizeof(file_size), stdin);
    file_size[strcspn(file_size, "\n")] = 0;

    printf("Enter File Type:\n");
    fgets(file_type, sizeof(file_type), stdin);
    file_type[strcspn(file_type, "\n")] = 0;

    printf("Enter Date Created:\n");
    fgets(date_created, sizeof(date_created), stdin);
    date_created[strcspn(date_created, "\n")] = 0;

    printf("Enter Description:\n");
    fgets(description, sizeof(description), stdin);
    description[strcspn(description, "\n")] = 0;

    /* Serialize JSON */
    snprintf(
        buffer,
        BUFFER_SIZE,
        "{"
        "\"File_Name\":\"%s\","
        "\"File_Size\":\"%s\","
        "\"File_Type\":\"%s\","
        "\"Date_Created\":\"%s\","
        "\"Description\":\"%s\""
        "}",
        file_name,
        file_size,
        file_type,
        date_created,
        description
    );

    /* Send to server */
    sendto(
        sockfd,
        buffer,
        strlen(buffer),
        0,
        (struct sockaddr *)&server_addr,
        sizeof(server_addr)
    );

    printf("\nJSON data sent to server:\n%s\n", buffer);

    close(sockfd);
    return 0;
}
