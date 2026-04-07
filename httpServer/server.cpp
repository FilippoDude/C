#include <iostream>
#include <arpa/inet.h>
using namespace std;

int openSocket(){
    cout << "Socket open.";
    char testo[] = "test";
    cout << testo;
    
    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    
    // creates the socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);
    
    // bind
    bind(server_fd, (struct sockaddr*)&addressm sizeof(address));
    
    // listen
    listen(server_fd, 3);
    
    // accept connection
    client_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
    
    // read data
    read(client_socket, buffer, 1024);
    cout << buffer;
    
    close(cliet_socket);
    close(server_fd);
    
    
    return 0;
}

int main() {
    openSocket();
  return 0;
}
