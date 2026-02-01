#pragma comment(lib,"ws2_32.lib ")
#define _CRT_SECURE_NO_WARNINGS
#include <winsock2.h>
#include <iostream>
#include <string>
using namespace std;

unsigned int greatest_common_divisor(unsigned int a, unsigned int b) {
    if (b == 0) return a;
    return greatest_common_divisor(b, a % b);
}

int main() {
    setlocale(LC_ALL, "rus");
    WORD wVersionRequested;
    WSADATA wsaData;
    wVersionRequested = MAKEWORD(2, 2);
    WSAStartup(wVersionRequested, &wsaData);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) {
        cout << "Ошибка socket: " << WSAGetLastError() << endl;
        return 1;
    }

    sockaddr_in local;
    local.sin_family = AF_INET;
    local.sin_port = htons(1280);
    local.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(s, (sockaddr*)&local, sizeof(local)) == SOCKET_ERROR) {
        cout << "Ошибка bind: " << WSAGetLastError() << endl;
        return 1;
    }

    if (listen(s, SOMAXCONN) == SOCKET_ERROR) {
        cout << "Ошибка listen: " << WSAGetLastError() << endl;
        return 1;
    }

    cout << "Сервер запущен и ожидает подключений..." << endl;

    while (true) {
        sockaddr_in remote;
        int size = sizeof(remote);
        SOCKET s2 = accept(s, (sockaddr*)&remote, &size);
        if (s2 == INVALID_SOCKET) {
            cout << "Ошибка accept: " << WSAGetLastError() << endl;
            continue;
        }

        char number1[256], number2[256];
        int bytesrec = recv(s2, number1, sizeof(number1), 0);
        if (bytesrec <= 0) { closesocket(s2); continue; }
        bytesrec = recv(s2, number2, sizeof(number2), 0);
        if (bytesrec <= 0) { closesocket(s2); continue; }
        int result = greatest_common_divisor(stoi(number1), stoi(number2));
        cout << "НОД(" << number1 << ", " << number2 << ") = " << result << endl;

        char buff[256];
        _itoa(result, buff, 10);
        send(s2, buff, strlen(buff) + 1, 0);

        closesocket(s2);
    }

    closesocket(s);
    WSACleanup();
    return 0;
}