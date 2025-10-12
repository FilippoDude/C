extern "C"
{
#include "UDP.h"
}

class UDP
{
  private:
  
  bool valid;
  
  public:
  
  UDP(uint16_t port_number)
  {
   if (UDP_init(port_number) >= 0)
     valid = true;
   else
       valid = false;
  }
  
  ~UDP (void)
  {
   if (valid)
     UDP_close();
  }
  
  bool isValid(void)
  {
   return valid;
  }
  
  int send(uint32_t ip_address, uint16_t port_number, uint8_t data[], int byte)
  {
   if (!valid)
     return -1;
   return UDP_send(ip_address, port_number, data, byte);
  }
  
  int receive(uint32_t *ip_address, uint16_t *port_number, uint8_t data[], int size)
  {
   if (!valid)
     return -1;
   return UDP_receive(ip_address, port_number, data, size);
  }
  
  int wait(unsigned long millisecond)
  {
   if (!valid)
     return -1;
   return UDP_wait(millisecond);
  }
};
