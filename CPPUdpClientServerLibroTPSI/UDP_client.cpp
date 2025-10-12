#include <string.h>
#include <time.h>
#include <iostream>

#include "UDP.hpp"

using namespace std;

#define PORT_NUMBER	12345
#define REQUEST		"DATETIME?"
#define TIMEOUT		1000 // 1000ms = 1s

int main(int argc, char* argv[]){
    uint8_t request[] = REQUEST;
    uint32_t timestamp;
    uint32_t ip_address;
    uint16_t port_number;
    int n;

    if (argc < 2)
    {
    cout << "Uso: " << argv[0] << " indirizzo-IP-server" << endl;
    return 0;
    }
 
    UDP socket(0);
    if (!socket.isValid())
    {
    cout << "Errore inizializzazione socket!" << endl;
    return 0;
    }
    ip_address = IP_to_bin(argv[1]);
    port_number = PORT_NUMBER;
    socket.send(ip_address, port_number, request, strlen((char*)request));
    if (socket.wait(TIMEOUT) > 0){
        if ((n = socket.receive(&ip_address, &port_number, (uint8_t*)&timestamp, sizeof(uint32_t))) == sizeof(uint32_t)){
            cout << "Timestamp: " << timestamp << endl;
            return 1;
        }
    }
    cout << "Nessuna risposta ricevuta!" << endl;
    return 0;
}
