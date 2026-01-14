#include "helpers.h"

static void decodeMessage(socketBuffer* cipher, socketBuffer* key, socketBuffer* plain)
{
    DEBUG_PRINTF("decoding message now\n");
    plain->length = cipher->length;
    plain->data = malloc(plain->length);
    for (int i = 0; i < cipher->length; i++)
    {
        int offset = (key->data[i] == ' ') ? 26 : key->data[i] - 65;
        int cipherCode = (cipher->data[i] == ' ') ? 26 : cipher->data[i] - 65;
        int plainCode = ((cipherCode - offset) + 27) % 27;
        plain->data[i] = (plainCode == 26) ? ' ' : plainCode + 65;
    }
}

int main(int argc, char *argv[])
{
    int connectionSocket;
    struct sockaddr_in serverAddress, clientAddress;
    socklen_t sizeOfClientInfo = sizeof(clientAddress);

    // Check usage & args
    if (argc < 2) 
    { 
        fprintf(stderr,"USAGE: %s port\n", argv[0]); 
        exit(1);
    } 

    int listenSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (listenSocket < 0) 
    {
        error(1, "ERROR opening socket");
    }

    setupServerAddress(&serverAddress, atoi(argv[1]));

    if (bind(listenSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) < 0)
    {
        error(1, "ERROR on binding");
    }

    listen(listenSocket, 5); 

    // Accept a connection, blocking if one is not available until one connects
    while(1)
    {
        connectionSocket = accept(listenSocket, (struct sockaddr *)&clientAddress, &sizeOfClientInfo); 
        if (connectionSocket < 0) error(-1, "ERROR on accept");
        
        // create a child process to handle the encoding to enable concurrent requests
        pid_t pid = fork();

        if (pid < 0) error(-1, "error on fork");

        if (pid == 0)
        {
            DEBUG_PRINTF("SERVER: Connected to client running at host %d port %d\n", 
                              ntohs(clientAddress.sin_addr.s_addr),
                              ntohs(clientAddress.sin_port));
            // check to make sure connection is with enc_client
            if (checkClient(connectionSocket, "dec_server"))
            {
                // receive cipher and key and generate plain
                socketBuffer cipher = receiveBuffer(connectionSocket);
                socketBuffer key = receiveBuffer(connectionSocket);
                socketBuffer plain = {0};
                decodeMessage(&cipher, &key, &plain);
                sendBuffer(connectionSocket, plain);

                free(plain.data);
                free(key.data);
                free(cipher.data);
            }

            close(connectionSocket);
        }
        else
        {
            close(connectionSocket);
        }

    }

    close(listenSocket); 
    return 0;
}
