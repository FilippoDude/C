#include <ctime>
#include <cstring>
#include <iostream>

#include "UDP.hpp"

using namespace std;

#define	PORT_NUMBER 12345
#define REQUEST	    "DATETIME?"
#define TIMEOUT	    1000 // 1000ms = 1s

int main(void){
  uint8_t buffer[1024];
  uint32_t ip_address;
  uint16_t port_number;
  uint32_t timestamp;
  int n;
  
  UDP socket(PORT_NUMBER);
  if (!socket.isValid())
  {
    cout << "Errore inizializzazione socket!" << endl;
    return 0;
  }

  while (1)
  {
    if (socket.wait(TIMEOUT) > 0){
    if ((n = socket.receive(&ip_address, &port_number, buffer, sizeof(buffer))) > 0){
      if (strncmp((char*)buffer, REQUEST, strlen(REQUEST)) == 0){
        timestamp = time(NULL);
        socket.send(ip_address, port_number, (uint8_t*)&timestamp,sizeof(uint32_t));
        }
      }
    }
  }
 return 1;
}
