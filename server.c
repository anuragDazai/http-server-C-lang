#include <stdio.h>
#include <winsock.h>
// remember to compile the code with -lws2_32 flag to link the winsock library.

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


    // now we listen for incoming connections on the socket.

    if (listen(server_socket, 3) == SOCKET_ERROR) { // we listen for the incoming connections on teh socket and we can have a backlog of 3 connections waiting to be accepted.
        printf("Listen failed. Error code: %d\n", WSAGetLastError());
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }
    printf("Server listening on port 8080...\n");


    // now we accept incoming connections from clients.
    while (1) { // we keep the server running indefinitely to accept multiple connections from clients.
        SOCKET client_socket; // we create a new socket for the client connection that we will accept.
        struct sockaddr_in client_addr; // we create a new struct to hold the client's address information.
        int client_addr_len = sizeof(client_addr); // we create a variable to hold the size of the client address struct.

        // Wait for and accept an incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len); //  here we first we accepet the incoming traffic from server_socket and then we fill up the client_addr struct with the information of the client that is trying to connect to us.
        if (client_socket == INVALID_SOCKET) {
            printf("Accept failed. Error code: %d\n", WSAGetLastError());
            closesocket(server_socket);
            WSACleanup();
            return 1;
        }
        printf("Client connected!\n");
        printf("Client IP: %s\n", inet_ntoa(client_addr.sin_addr)); // we print the ip address of the client that is trying to connect to us.
        
        // now we fetch the client request and send a response back to the client.
        
        char request[1024]; 
        recv(client_socket, request, sizeof(request), 0); // we receive the request from the client and store it in the request buffer.
        printf("Received request: %s\n", request); // we print the request that we received from the client
        // then we open the index.html file and send it back to the client as a response.
        FILE *file = fopen("public/index.html", "rb");
        if (file == NULL) { // if the file is not found we send a 404 error back to the client.
            const char *not_found =
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/plain\r\n\r\n"
            "404 - index.html not found";
            send(client_socket, not_found, strlen(not_found), 0);
        } else {
            char body[4096];
            size_t bytes_read = fread(body, 1, sizeof(body), file);
            fclose(file);
            
            // 3. Build the HTTP header and send header + HTML body
            char header[256]; // this ist eh actual header we send to the client first. it's a string array that we fill up with the necessary information for the client to understand what we are sending back to it.
            int header_len = snprintf(header, sizeof(header),
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: %zu\r\n"
            "\r\n",
            bytes_read);
            
            send(client_socket, header, header_len, 0); // we send to teh client socket first the header file 
            // then we send the body of the html file to the client socket.
            send(client_socket, body, bytes_read, 0);
        }
        closesocket(client_socket); // we close the client socket after we are done with it.
    }


    // now at last we close the scoket.
    closesocket(server_socket); // closing the socket and free up the memory for ip and all.
    WSACleanup();

    return 0;
}   