#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <string.h>


#define BUFFER_SIZE 1024 // Grandezza massima di byte che riesce a leggere alla volta
int sendData(int socketId){
    struct sockaddr_in addr;
    char data[1024] = "ciao";
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = 0;
    addr.sin_port = htons(8081);
    int sendtoResult = sendto(socketId, (void * ) data, sizeof(data), 0, (struct sockaddr*) &addr, sizeof(addr));
    if(sendtoResult < 0){
        return -1;
    }
    
    // Aspetta risposta da parte del server
    // Si riutilizza la variabile addr dichiarata prima
    printf("Iniziata fase di ascolto per risposta da parte del server...\n");
    char buffer[BUFFER_SIZE]; // Contenitore di byte con grandezza massima di 1024 byte
    socklen_t addrLen = sizeof(addr);
    ssize_t byteRicevuti = recvfrom(
        socketId,
        buffer,
        BUFFER_SIZE, // Qui andiamo a mettere il numero di byte (Quindi la buffer size)
        0,
        (struct sockaddr*)&addr,
        &addrLen
    );

    if (byteRicevuti < 0) {
        perror("recvfrom");
    }

    printf( // Print finale
        "Ricevuti %zd byte da %s:%d: %s\n",
        byteRicevuti,
        inet_ntoa(addr.sin_addr),
        ntohs(addr.sin_port),
        buffer
    );
    
    return 0;
}

int main(int argc, char *argv[]) {
    int socketId = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET; // DEVE COMBACIARE CON PARAMETRO DOMAIN NEL SOCKET
    addr.sin_addr.s_addr = 0;
    addr.sin_port = htons(8082); // CONVERTE IN BIG ENDIAN (standard network)
    int bindResult = bind(socketId, (struct sockaddr*) &addr, sizeof(addr));
    if(bindResult < 0){
        close(socketId);
        return -1;
    }
    sendData(socketId);
    return 0;
}
