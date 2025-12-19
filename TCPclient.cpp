#include <winsock2.h>
#include <iostream>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define SERVER_IP "127.0.0.1"  // Для сети заменить на IP сервера
#define PORT 12345

struct Message {
    int id;
    float value;
    char text[100];
};

int main() {
    WSADATA wsaData;
    SOCKET clientSocket;
    sockaddr_in serverAddr;
    
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serverAddr.sin_port = htons(PORT);
    
    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == 0) {
        cout << "Подключено к серверу" << endl;
        
        Message msg = {100, 3.14f, "Привет от клиента"};
        
        send(clientSocket, (char*)&msg, sizeof(msg), 0);
        cout << "Отправлено серверу" << endl;
        
        recv(clientSocket, (char*)&msg, sizeof(msg), 0);
        cout << "Ответ от сервера: ID=" << msg.id 
             << ", Value=" << msg.value 
             << ", Text=" << msg.text << endl;
    } else {
        cout << "Ошибка подключения!" << endl;
    }
    
    closesocket(clientSocket);
    WSACleanup();
    return 0;
}