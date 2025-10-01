#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <string.h>
#include <string.h>
#define BUFFER_SIZE 1024 // Grandezza massima di byte che riesce a leggere alla volta
int receiveFrom(int socketId){
	char buffer[BUFFER_SIZE]; // Contenitore di byte con grandezza massima di 1024 byte
	struct sockaddr_in addr;
	socklen_t addrLen = sizeof(addr);
	while (1) { // loop infinito che ascolta per messaggi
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
            continue;
        }

        printf( // Print finale
            "Ricevuti %zd byte da %s:%d: %s\n",
            byteRicevuti,
            inet_ntoa(addr.sin_addr),
            ntohs(addr.sin_port),
            buffer
        );
        
        // Manda una risposta al client
        char data[1024] = "Messaggio arrivato ";
        strcat(data, buffer);
        sendto(socketId, (void *) data, sizeof(data), 0, (struct sockaddr*) &addr, sizeof(addr));
    }
}
int main(int argc, char *argv[]) {
    int socketId = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET; // DEVE COMBACIARE CON PARAMETRO DOMAIN NEL SOCKET
    addr.sin_addr.s_addr = 0;
    addr.sin_port = htons(8081); // CONVERTE IN BIG ENDIAN (standard network)
    int bindResult = bind(socketId, (struct sockaddr*) &addr, sizeof(addr));
    if(bindResult < 0){
		perror("bind failed");
        close(socketId);
        return -1;
    }
    receiveFrom(socketId);
    return -1;
}
