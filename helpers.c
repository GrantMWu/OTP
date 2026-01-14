#include "helpers.h"

void error(int exit_code, const char *msg) 
{
    perror(msg);
    if (exit_code >= 0 ) exit(exit_code);
} 

void checkServer(int socketFD, int port, char* server)
{
    socketBuffer message;
    message.data = server;
    message.length = strlen(server);
    sendBuffer(socketFD, message);

    message = receiveBuffer(socketFD);
    if (strncmp(message.data, "accept", 6) != 0)
    {
        free(message.data);
        fprintf(stderr, "Error: could not contact %s on port %d\n", server, port);
        exit(2);
    }
    else
    {
        DEBUG_PRINTF("Succesfully connected with correct server\n");
        free(message.data);
    }
}

bool checkClient(int connectionSocket, char* server)
{
    char accept[] = "accept";
    char reject[] = "reject";
    socketBuffer message = receiveBuffer(connectionSocket);
    if (strncmp(message.data, server, 10) != 0)
    {
        strncpy(message.data, reject, strlen(reject));
        message.length = strlen(reject);
        sendBuffer(connectionSocket, message);
        free(message.data);
        fprintf(stderr, "Incorrect client tried connecting\n");
        return false;
    }
    else
    {
        strncpy(message.data, accept, strlen(accept));
        message.length = strlen(accept);
        sendBuffer(connectionSocket, message);
        free(message.data);
        return true;
    }
}

void fileToBuffer(char* filepath, socketBuffer* buffer)
{
    socketBuffer b;

    FILE* fileptr = fopen(filepath, "r"); 
    if (fileptr == NULL) error(1, "Error opening file");

    // get size of file 
    fseek(fileptr, 0, SEEK_END);
    int size = ftell(fileptr);
    rewind(fileptr);

    // allocate space for the data
    b.data = malloc(size);
    fread(b.data, 1, size, fileptr);

    // strip newline
    if (size > 0 && b.data[size - 1] == '\n')
    {
        size -= 1;
    }
    
    b.length = size;

    for (int i = 0; i < size; i++)
    {
        if ((b.data[i] != 32 && b.data[i] < 65) || (b.data[i] > 90))
        {
            free(b.data);
            fprintf(stderr, "enc_client error: input contains bad character\n");
            exit(1);
        }
    }

    *buffer = b;
    fclose(fileptr);
}

socketBuffer receiveBuffer(int connectionSocket)
{
    socketBuffer b = {0};

    // Get the length of buffer from the sender (make a buffer of that size)
    safeRecv(connectionSocket, &b.length, sizeof(b.length));
    b.length = ntohl(b.length);
    DEBUG_PRINTF("The sender told me to expect a buffer with %d bytes\n", b.length);
    b.data = malloc(b.length); 

    // Get the plaintext from the client
    safeRecv(connectionSocket, b.data, b.length);
    DEBUG_PRINTF("I received this text buffer from the sender: \n");
    DEBUG_PRINTF("\"%.*s\"\n\n", b.length, b.data);

    return b;
}

void sendBuffer(int socketFD, socketBuffer buffer)
{
    // Tell receiver how many bytes to expect
    int length_n = htonl(buffer.length);
    safeSend(socketFD, &length_n, sizeof(length_n));
    DEBUG_PRINTF("Told receiver to expect %d bytes\n", buffer.length);

    // put file into a buffer and send it
    safeSend(socketFD, buffer.data, buffer.length);
    DEBUG_PRINTF("sent the buffer with the contents: \n");
    DEBUG_PRINTF("\"%.*s\"\n\n", buffer.length, buffer.data);
}

void setupServerAddress(struct sockaddr_in* address, int portNumber)
{
    memset((char*) address, '\0', sizeof(*address)); 
    address->sin_family = AF_INET;
    address->sin_port = htons(portNumber);
    address->sin_addr.s_addr = INADDR_ANY;
}

void setupClientAddress(struct sockaddr_in* address, int portNumber)
{
    // Clear out the address struct
    memset((char*) address, '\0', sizeof(*address)); 

    address->sin_family = AF_INET;
    address->sin_port = htons(portNumber);

    struct hostent* hostInfo = gethostbyname("localhost"); 
    if (hostInfo == NULL) 
    { 
        fprintf(stderr, "CLIENT: ERROR, no such host\n"); 
        exit(0); 
    }
    // Copy the first IP address from the DNS entry to sin_addr.s_addr
    memcpy((char*) &address->sin_addr.s_addr, 
        hostInfo->h_addr_list[0],
        hostInfo->h_length);
}

void safeRecv(int sockFD, void* buffer, size_t size)
{
    int bytesReceived = 0;

    while (bytesReceived < (int)size)
    {
        char* location = (char*)buffer + bytesReceived;
        int length = (int)size - bytesReceived;
        int n = recv(sockFD, location , length, 0);
        if (n < 0) error(-1, "ERROR reading from socket"); 
        bytesReceived += n;
    } 
}

void safeSend(int socketFD, void* buffer, size_t size)
{
    int bytesSent = 0;

    while (bytesSent < (int)size)
    {
       char* location = (char*)buffer + bytesSent;
       int length = (int)size - bytesSent;
       int n = send(socketFD, location , length, 0);
       if (n < 0) error(-1, "ERROR reading from socket"); 
       bytesSent += n;
    }
}
