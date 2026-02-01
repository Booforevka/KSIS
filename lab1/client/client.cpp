#pragma comment(lib,"ws2_32.lib ")
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <iostream> 
#include <stdio.h> 
#include <stdlib.h>
#include<string>
using namespace std;
int main() {
    setlocale(LC_ALL, "rus");
    WORD wVersionRequested;
    WSADATA wsaData;
    wVersionRequested = MAKEWORD(2, 2);
    WSAStartup(wVersionRequested, &wsaData);

    while (true) {
        SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
        if (s == INVALID_SOCKET) {
            cout << "Ошибка создания сокета: " << WSAGetLastError() << endl;
            continue;
        }

        struct sockaddr_in peer;
        peer.sin_family = AF_INET;
        peer.sin_port = htons(1280);
        peer.sin_addr.s_addr = inet_addr("127.0.0.1");


        if (connect(s, (struct sockaddr*)&peer, sizeof(peer)) == SOCKET_ERROR) {
            cout << "Ошибка подключения: " << WSAGetLastError() << endl;
            closesocket(s);
            continue;
        }

        char buf[255], word2[256], b[255];
        cout << "Введите первое число: " << endl;
        cin.getline(buf, 100, '\n');
        if (string(buf) == "-1") {
            cout << "Выход из программы ";
            closesocket(s);
            break;
        }

        cout << "Введите второе число: " << endl;
        cin.getline(word2, 100, '\n');
        if (string(word2) == "-1") {
            cout << "Выход из программы ";
            closesocket(s);
            break;
        }

        send(s, buf, strlen(buf) + 1, 0);
        send(s, word2, strlen(word2) + 1, 0);

        if (recv(s, b, sizeof(b), 0) > 0) {
            cout << "Результат НОД двух чисел = " << b << endl;
        }

        closesocket(s); 
    }

    WSACleanup();
    return 0;
}