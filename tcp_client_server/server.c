#include <arpa/inet.h>  
#include <errno.h>     
#include <stdio.h>     
#include <stdlib.h>     
#include <string.h>    
#include <sys/socket.h> 
#include <unistd.h>  




int main(int argc,char **argv){
    
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <Port>\n", argv[0]);
        return 1;
    }

    char *endptr = NULL;
    errno = 0;
    long parsed_port = strtol(argv[1], &endptr, 10);
    if (errno != 0 || endptr == argv[1] || *endptr != '\0' || parsed_port < 1 || parsed_port > 65535)
    {
        fprintf(stderr, "Error: Port must be a whole number between 1 and 65535.\n");
        return 1;
    }
    int port = (int)parsed_port;
    

    int server_socket,client_socket;
    server_socket=socket(AF_INET,SOCK_STREAM,0);
    if(server_socket==-1){
         perror("Could not create server socket");
        return 1;
    }
    printf("server soceket created\n");
    int reuse=1;
    if(setsockopt(server_socket,SOL_SOCKET,SO_REUSEADDR,&reuse,sizeof(reuse))<0){
        perror("Could not set SO_REUSEADDR");
        close(server_socket);
        return 1;
    }
    struct sockaddr_in server_addr, client_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    memset(&client_addr, 0, sizeof(client_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons((uint16_t)port);
    server_addr.sin_len = sizeof(server_addr); 
    server_addr.sin_addr.s_addr = INADDR_ANY;
    printf("Binding socket  to address %d",port);
    if(bind(server_socket,(struct sockaddr*)&server_addr,sizeof(server_addr))<0){
        perror("Bind failed");
        close(server_socket);
        return 1;
    }
    printf("Bind successful.\n");
    if (listen(server_socket, 3) < 0)
    {
        perror("Listen failed");
        close(server_socket);
        return 1;
    }
    printf("Server listening on port %d...\n", port);
    printf("Waiting for incoming connections...\n");

        socklen_t client_addr_size = sizeof(client_addr);
        client_socket=accept(server_socket,(struct sockaddr*)&client_addr,&client_addr_size);
        if(client_socket<0){
             perror("Accept failed");
        close(server_socket);
        return 1;
        }
            char client_ip[INET_ADDRSTRLEN];
            const char* shown_ip=inet_ntop(AF_INET,&client_addr.sin_addr,client_ip,sizeof(client_ip));
                printf("Connection accepted from %s:%d\n", shown_ip != NULL ? shown_ip : "an unknown address",  
                        ntohs(client_addr.sin_port));
 char client_message[2000];
    ssize_t read_size; 
        memset(client_message, 0, sizeof(client_message));
            read_size = recv(client_socket, client_message, sizeof(client_message) - 1, 0);

 if (read_size > 0)
    {
        printf("Client message: %s\n", client_message);

        // Prepare and send a reply back to the client.
        const char *reply_message = "hello back from server\n";
        // `write()` is another function for sending data, similar to `send()`.
        // Like `send()`, it returns -1 if it fails.
        if (write(client_socket, reply_message, strlen(reply_message)) < 0)
        {
            perror("Write failed");
        }
        else
        {
            printf("Reply sent to client.\n");
        }
    }
    else if (read_size == 0)
    {
        printf("Client disconnected.\n");
    }
    else
    {
        perror("Receive failed");
    }





close(client_socket);
    close(server_socket);
    printf("Sockets closed. Server shutting down.\n");





            return 0;

}
