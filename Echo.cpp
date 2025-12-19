#include <winsock2.h>
#include <iostream>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 12346

struct Message {
    int id;
    float value;
    char text[100];
};

int main() {
    WSADATA wsaData;
    SOCKET serverSocket;
    sockaddr_in serverAddr, clientAddr;
    int clientAddrSize = sizeof(clientAddr);
    
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
    
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);
    
    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    
    cout << "UDP Эхо-сервер запущен на порту " << PORT << endl;
    
    while (true) {
        Message msg;
        
        recvfrom(serverSocket, (char*)&msg, sizeof(msg), 0,
                (sockaddr*)&clientAddr, &clientAddrSize);
        
        cout << "Получено UDP: ID=" << msg.id 
             << ", Value=" << msg.value 
             << ", Text=" << msg.text << endl;
        
        // Эхо-ответ
        sendto(serverSocket, (char*)&msg, sizeof(msg), 0,
               (sockaddr*)&clientAddr, clientAddrSize);
    }
    
    closesocket(serverSocket);
    WSACleanup();
    return 0;
}