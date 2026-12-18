#include <stdio.h>
#include <winsock2.h>

int main(){
    WSADATA wsa; // empty struct will contain the winsock data.
    SOCKET server_socket;

    // Initialize Winsock and check if the handshake between the code and the dll file can be establish.
    
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { // passed wsa to fill with startup info.
        printf("Failed to initialize Winsock. Error Code: %d\n", WSAGetLastError());
        return 1; // exit with error code 1 if initialization fails.
    }
    printf("Winsock initialized successfully.\n");

    // create a TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); // AF_INET for IPv4, SOCK_STREAM for TCP, IPPROTO_TCP for TCP protocol.
    if(server_socket == INVALID_SOCKET){
        printf("failed to create asocket and code is: %d\n", WSAGetLastError());
        WSACleanup(); // we closes the opened soceket  and shut it down completely.
        return 1;
    }
    printf("Created teh Socket Successfully");

    // now at last we close the scoket.
    closesocket(server_socket); // closing the socket and free up the memory for ip and all.
    WSACleanup();

    return 0;
}   