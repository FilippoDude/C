#include <iostream>
using namespace std;

int openSocket(){
    cout << "Socket open.";
    char testo[] = "test";
    cout << testo;
    return 1;
}

int main() {
    openSocket();
  return 0;
}