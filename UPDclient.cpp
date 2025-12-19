#include <winsock2.h>
#include <iostream>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define SERVER_IP "127.0.0.1"  // Для сети заменить на IP сервера
#define PORT 12346

struct Message {
    int id;
    float value;
    char text[100];
};

int main() {
    WSADATA wsaData;
    SOCKET clientSocket;
    sockaddr_in serverAddr;
    int serverAddrSize = sizeof(serverAddr);
    
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    
    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
    
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serverAddr.sin_port = htons(PORT);
    
    Message msg = {200, 1.618f, "UDP сообщение"};
    
    // Отправка данных
    sendto(clientSocket, (char*)&msg, sizeof(msg), 0,
           (sockaddr*)&serverAddr, serverAddrSize);
    cout << "UDP сообщение отправлено" << endl;
    
    // Получение эхо-ответа
    recvfrom(clientSocket, (char*)&msg, sizeof(msg), 0,
             (sockaddr*)&serverAddr, &serverAddrSize);
    
    cout << "Эхо-ответ: ID=" << msg.id 
         << ", Value=" << msg.value 
         << ", Text=" << msg.text << endl;
    
    closesocket(clientSocket);
    WSACleanup();
    return 0;
}