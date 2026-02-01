#pragma comment(lib,"ws2_32.lib ")
#define _CRT_SECURE_NO_WARNINGS 
#include <winsock2.h>
#include <iostream>
#include<process.h>
#include<stdlib.h>
#include <string>
using namespace std;

int main(void) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "rus");
    WORD wVersionRequested;
    WSADATA wsaData;
    wVersionRequested = MAKEWORD(2, 2);
    WSAStartup(wVersionRequested, &wsaData);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == INVALID_SOCKET) {
        cout << "Ошибка socket: " << WSAGetLastError() << endl;
        return 0;
    }
    sockaddr_in ad;
    ad.sin_family = AF_INET;
    ad.sin_port = htons(1024);
    ad.sin_addr.s_addr = 0;
    if (bind(s, (struct sockaddr*)&ad, sizeof(ad)) == SOCKET_ERROR) {
        cout << "Bind ошибка!" << endl;
        closesocket(s);
        WSACleanup();
        return 0;
    }
    cout << "Сервер запущен ... \n";
    char buff[200];
    int addrlen;
    while (true)
    {
        addrlen = sizeof(ad);
        memset(buff, 0, sizeof(buff));


        int rv = recvfrom(s, buff, sizeof(buff)-1, 0, (struct sockaddr*) & ad, &addrlen);


        if (rv == SOCKET_ERROR) {
            cout << "Ошибка приёма!" << endl;
            continue;
        }
        buff[rv] = '\0';
        cout << "Принят с клиента: \"" << buff << "\"" << endl;

        int originalLength = strlen(buff);
        cout << "Длина строки: " << originalLength << endl;

        int deletedCount = 0;
        char result[200];

        
        if (originalLength == 10) {
            int j = 0;
            for (int i = 0; i < originalLength; i++) {
                
                if (buff[i] >= 'A' && buff[i] <= 'Z') {
                    deletedCount++;
                }
                else {
                    result[j++] = buff[i];
                }
            }
            result[j] = '\0';

            cout << "Удаление A-Z..." << endl;
            cout << "Кол-во удаленных символов: " << deletedCount << endl;
            cout << "Итог: \" " << result << "\"" << endl;
        }
        else {
            
            strcpy(result, buff);
            cout << "Длинна не 10 " << endl;
        }

        char response[300];
        sprintf(response, "Результат: %s | Удалено: %d", result, deletedCount);

        
        sendto(s, response, strlen(response), 0,
            (struct sockaddr*)&ad, addrlen);

        cout << "Ответ отправлен" << endl << endl;
    }

    closesocket(s);
    WSACleanup();
}
