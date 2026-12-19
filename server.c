#include <stdio.h>
#include <winsock.h>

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

    // Configure the intended server properties to the socket that we opened. We will bind the socket to a specific port and address.

    struct sockaddr_in server_addr; // we fill up server_addr struct with all teh necessary information for the socket to bind to a specific port and address.
    server_addr.sin_family = AF_INET; // set the address family to IPv4.
    server_addr.sin_port = htons(8080); // convwting machine byte order to network byte order for the port number 8080.
    server_addr.sin_addr.s_addr = INADDR_ANY; // listen for incoming connections on all available network interfaces

    // now we actually bind the socket to the specified address and port.

    if(bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR){ // then we bind the configurations with the actual socket that we created.
        printf("Failed to bind the socket. Error Code: %d\n", WSAGetLastError());
        closesocket(server_socket); // closing the socket and free up the memory for ip and all.
        WSACleanup(); // we closes the opened soceket  and shut it down completely.
        return 1;
    }
    printf("Socket bound to port 8080 successfully.\n");


    // now at last we close the scoket.
    closesocket(server_socket); // closing the socket and free up the memory for ip and all.
    WSACleanup();

    return 0;
}   