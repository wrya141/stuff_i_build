#include <errno.h>  
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>   
#include <stdlib.h>   
#include <string.h>    
#include <unistd.h>     
#include <sys/socket.h>
#include <arpa/inet.h>


int main(int argc,char **argv){

    if(argc !=4){
        fprintf(stderr,"%s error, provide <server Ip> <port> <message>\n",argv[0]);
        return 1;
    }
    char * serverIp = argv[1];
    char * message = argv[3];
    char *endptr = NULL;
    errno = 0;
    long p_port =strtol(argv[2],&endptr,10);
    if(errno!=0||endptr==argv[2]||*endptr!='\0'||p_port<1 ||p_port>65535){
        fprintf(stderr, "Error port must a be a whole number between 1 and 65535\n");
        return 1;
    }
    int port=(int)p_port;
    int client_socket;
    printf("create client socket\n");
    client_socket=socket(AF_INET, SOCK_STREAM, 0);
    if(client_socket ==-1){
        fprintf(stderr, "couldn't open a socket\n ");
        return 1;

    }
    printf("socket created\n");

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons((uint16_t)port);
    if (inet_pton(AF_INET, serverIp, &server_addr.sin_addr) != 1)
    {
        fprintf(stderr, "Error: '%s' is not a valid IPv4 address.\n", serverIp);
        close(client_socket);
        return 1;
    }
    printf("connecting to the server\n");
      if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        close(client_socket);
        return 1;
    }
    printf("send message : %s ",message);
    if(send(client_socket,message,strlen(message),0)<0){
        close(client_socket);
        return 1;
    }

char server_reply[2000];
    ssize_t recv_size; 
memset(&server_reply, 0, sizeof(server_reply));


recv_size=recv(client_socket, server_reply, sizeof(server_reply)-1, 0);
if(recv_size<0){
     perror("Receive failed");
        close(client_socket);
        return 1;
}
    printf("Server reply: %s\n", server_reply);
close(client_socket);
    printf("Connection closed.\n");









    return 0;
}
