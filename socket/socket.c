/*
=================================================================
SOCKET – INTER PROCESS COMMUNICATION (IPC)
=================================================================

THIS PROGRAM DEMONSTRATES:
1. What a socket is in Linux
2. How two processes communicate using sockets
3. How server and client are created
4. How data is sent and received
5. How sockets work for local IPC

DEFINITION:
A socket is an IPC mechanism that allows
processes to communicate with each other
either on the same machine or over a network.

KEY POINTS:
- Socket supports bidirectional communication
- Works between unrelated processes
- Can be local (same system) or network-based
- Uses client-server model
- Reliable communication using TCP

WHY SOCKET?
- Client-server communication
- Network applications
- Full-duplex data exchange

IMPORTANT APIs:
socket()   -> Create socket
bind()     -> Bind socket to address
listen()   -> Listen for connections
accept()   -> Accept client connection
connect()  -> Connect to server
send()     -> Send data
recv()     -> Receive data
close()    -> Close socket

WHAT THIS PROGRAM DOES (STEP BY STEP):

SERVER PROCESS FLOW:
STEP 1: Create a socket
STEP 2: Bind socket to local address
STEP 3: Listen for client connection
STEP 4: Accept client connection
STEP 5: Receive message from client
STEP 6: Send response to client

CLIENT PROCESS FLOW:
STEP 1: Create a socket
STEP 2: Connect to server
STEP 3: Send message to server
STEP 4: Receive response from server

EXPECTED OUTPUT (WHEN PROGRAM IS RUN):

SERVER TERMINAL:
Server waiting for connection...
Server received: Hello from Client

CLIENT TERMINAL:
Client sent message
Client received: Hello from Server

NOTE:
Run this program in TWO terminals.
- One as server
- One as client

=================================================================
*/

#include <stdio.h>          // For printf()
#include <string.h>         // For strlen(), strcpy()
#include <unistd.h>         // For close()
#include <sys/socket.h>     // For socket APIs
#include <sys/un.h>         // For UNIX domain socket

#define SOCKET_PATH "/tmp/my_socket"

/*
-----------------------------------------------------------------
MAIN FUNCTION
-----------------------------------------------------------------
This program can act as either:
- Server
- Client

Based on user choice.
*/
int main()
{
    int sockfd, connfd;
    struct sockaddr_un addr;
    char buffer[100];
    int choice;

    /*
    Ask user to choose server or client
    */
    printf("Enter 1 for Server, 2 for Client: ");
    scanf("%d", &choice);

    /*
    STEP 1: Create socket
    ---------------------
    AF_UNIX -> Local IPC
    SOCK_STREAM -> Reliable, connection-oriented
    */
    sockfd = socket(AF_UNIX, SOCK_STREAM, 0);

    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    /*
    SERVER PROCESS
    --------------
    */
    if (choice == 1)
    {
        /*
        STEP 2 (Server): Bind socket
        -----------------------------
        */
        unlink(SOCKET_PATH);
        bind(sockfd, (struct sockaddr *)&addr, sizeof(addr));

        /*
        STEP 3 (Server): Listen
        -----------------------
        */
        listen(sockfd, 1);
        printf("Server waiting for connection...\n");

        /*
        STEP 4 (Server): Accept connection
        ----------------------------------
        */
        connfd = accept(sockfd, NULL, NULL);

        /*
        STEP 5 (Server): Receive data
        ------------------------------
        */
        recv(connfd, buffer, sizeof(buffer), 0);
        printf("Server received: %s\n", buffer);

        /*
        STEP 6 (Server): Send response
        -------------------------------
        */
        strcpy(buffer, "Hello from Server");
        send(connfd, buffer, strlen(buffer) + 1, 0);

        close(connfd);
    }

    /*
    CLIENT PROCESS
    --------------
    */
    else if (choice == 2)
    {
        /*
        STEP 2 (Client): Connect to server
        ----------------------------------
        */
        connect(sockfd, (struct sockaddr *)&addr, sizeof(addr));

        /*
        STEP 3 (Client): Send message
        ------------------------------
        */
        strcpy(buffer, "Hello from Client");
        send(sockfd, buffer, strlen(buffer) + 1, 0);
        printf("Client sent message\n");

        /*
        STEP 4 (Client): Receive response
        ---------------------------------
        */
        recv(sockfd, buffer, sizeof(buffer), 0);
        printf("Client received: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}

/*
=================================================================
SHORT NOTES – QUICK REVISION
=================================================================

1. Socket enables full-duplex communication
2. Works between unrelated processes
3. Client-server communication model
4. socket() creates communication endpoint
5. bind() assigns address
6. listen() waits for connections
7. accept() accepts client
8. send() and recv() transfer data

DEFINITION (IN SIMPLE WORDS):
A socket is a communication endpoint
that allows processes to send and receive
data either locally or over a network.

REAL-TIME EXAMPLES:
- Web servers
- Chat applications
- Client-server systems

=================================================================
*/

