#pragma comment(lib,"ws2_32.lib ")
#include <stdio.h>
#include <string.h>
#include <winsock2.h>
#include<WS2tcpip.h>
#include <windows.h>
#include <iostream>

#define _CRT_SECURE_NO_WARNINGS 
#define _WINSHOCK_DEPRECATED_NO_WARNINGS
using namespace std;

int main(void) {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "rus");
    char buf[100], response[300];
    WORD wVersionRequested;
    WSADATA wsaData;
    int err;

    wVersionRequested = MAKEWORD(2, 2);
    err = WSAStartup(wVersionRequested, &wsaData);

    if (err != 0) {
        cout << "WSAStartup failed!" << endl;
        return 0;
    }

    
    SOCKET s;
    s = socket(AF_INET, SOCK_DGRAM, 0);

    if (s == INVALID_SOCKET) {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 0;
    }

    
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(1024);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    int addrLen = sizeof(serverAddr);

    while (true) {
        cout << "Введите строку на английском (exit для выхода): ";
        cin.getline(buf, 100, '\n');

        
        if (strcmp(buf, "exit") == 0) {
            cout << "Завершение программы " << endl;
            break;
        }

        
        int sent = sendto(s, buf, strlen(buf), 0,
            (struct sockaddr*)&serverAddr, addrLen);

        if (sent == SOCKET_ERROR) {
            cout << "Ошибка отправки" << endl;
            continue;
        }

        cout << "Отправлен серверу " << buf << "\" ("
            << strlen(buf) << " символов)" << endl;

        
        memset(response, 0, sizeof(response));
        int rv = recvfrom(s, response, sizeof(response) - 1, 0,
            (struct sockaddr*)&serverAddr, &addrLen);

        if (rv == SOCKET_ERROR) {
            cout << "Receive error!" << endl;
            continue;
        }

        response[rv] = '\0';
        cout << "Ответ сервера " << response << endl << endl;
    }

    closesocket(s);
    WSACleanup();

    return 0;
}