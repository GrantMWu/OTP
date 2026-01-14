#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>       
#include <arpa/inet.h>
#include <sys/types.h>  // ssize_t
#include <sys/socket.h> // send(),recv()
#include <sys/stat.h>
#include <netdb.h>      // gethostbyname()

#define DEBUG_MODE 0
#if DEBUG_MODE
#define DEBUG_PRINTF(...) printf("DEBUG: " __VA_ARGS__)
#else
#define DEBUG_PRINTF(...)
#endif

typedef struct
{
    char* data;
    int length;
} socketBuffer;

void error(int exit_code, const char *msg);
void checkServer(int socketFD, int port, char* server);
bool checkClient(int connectionSocket, char* server);
socketBuffer receiveBuffer(int connectionSocket);
void sendBuffer(int socketFD, socketBuffer buffer);
void fileToBuffer(char* filepath, socketBuffer* buffer);
void setupClientAddress(struct sockaddr_in* address, int portNumber);
void setupServerAddress(struct sockaddr_in* address, int portNumber);
void safeRecv(int sockFD, void* buffer, size_t size);
void safeSend(int socketFD, void* buffer, size_t size);
