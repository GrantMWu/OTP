#include "helpers.h"

static void encodeMessage(socketBuffer* plain, socketBuffer* key, socketBuffer* cipher)
{
    DEBUG_PRINTF("encoding message now\n");
    cipher->length = plain->length;
    cipher->data = malloc(cipher->length);
    for (int i = 0; i < plain->length; i++)
    {
        int offset = (key->data[i] == ' ') ? 26 : key->data[i] - 65;
        int plainCode = (plain->data[i] == ' ') ? 26 : plain->data[i] - 65;
        int cipherCode = (plainCode + offset) % 27;
        cipher->data[i] = (cipherCode == 26) ? ' ' : cipherCode + 65;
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
            if (checkClient(connectionSocket, "enc_server"))
            {
                // receive text and key and generate cipher
                socketBuffer plain = receiveBuffer(connectionSocket);
                socketBuffer key = receiveBuffer(connectionSocket);
                socketBuffer cipher = {0};
                encodeMessage(&plain, &key, &cipher);
                sendBuffer(connectionSocket, cipher);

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
