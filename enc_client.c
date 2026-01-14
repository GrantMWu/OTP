#include "helpers.h"


int main(int argc, char *argv[]) {
    int socketFD;
    struct sockaddr_in serverAddress;

    // Check usage & args
    if (argc < 4) 
    { 
        fprintf(stderr,"USAGE: %s plaintext key port\n", argv[0]); 
        exit(0); 
    } 

    socketFD = socket(AF_INET, SOCK_STREAM, 0); 
    if (socketFD < 0) error(0, "CLIENT: ERROR opening socket");

    setupClientAddress(&serverAddress, atoi(argv[3]));
    if (connect(socketFD, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0)
    {
        error(0, "CLIENT: ERROR connecting");
    }
   
    DEBUG_PRINTF("CLIENT: Connected to server running at host %d port %d\n", 
                      ntohs(serverAddress.sin_addr.s_addr),
                      ntohs(serverAddress.sin_port));

    // check to make sure connection is with enc_server
    checkServer(socketFD, atoi(argv[3]), "enc_server");

    // send the text and key to be encrypted
    socketBuffer plain, key;
    fileToBuffer(argv[1], &plain);
    fileToBuffer(argv[2], &key);

    // reject invalid key lengths
    if (plain.length > key.length)
    {
        fprintf(stderr, "Error: key '%s' is too short\n", argv[2]);
        free(plain.data);
        free(key.data);
        exit(1);
    }

    sendBuffer(socketFD, plain);
    sendBuffer(socketFD, key);

    // receive the encrypted text
    socketBuffer cipher = receiveBuffer(socketFD);
    printf("%.*s\n", cipher.length, cipher.data);

    close(socketFD); 
    free(plain.data);
    free(key.data);
    free(cipher.data);
    return 0;
}
