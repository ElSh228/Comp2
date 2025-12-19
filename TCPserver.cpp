#include <winsock2.h>
#include <iostream>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 12345

struct Message {
    int id;
    float value;
    char text[100];
};

int main() {
    WSADATA wsaData;
    SOCKET serverSocket, clientSocket;
    sockaddr_in serverAddr, clientAddr;
    int clientAddrSize = sizeof(clientAddr);
    
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);
    
    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 5);
    
    cout << "TCP Сервер запущен на порту " << PORT << endl;
    
    while (true) {
        clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientAddrSize);
        cout << "Клиент подключен!" << endl;
        
        Message msg;
        recv(clientSocket, (char*)&msg, sizeof(msg), 0);
        cout << "Получено: ID=" << msg.id 
             << ", Value=" << msg.value 
             << ", Text=" << msg.text << endl;
        
        // Модифицируем сообщение и отправляем обратно
        msg.id++;
        msg.value *= 2;
        strcat_s(msg.text, " [обработан сервером]");
        send(clientSocket, (char*)&msg, sizeof(msg), 0);
        
        closesocket(clientSocket);
    }
    
    closesocket(serverSocket);
    WSACleanup();
    return 0;
}