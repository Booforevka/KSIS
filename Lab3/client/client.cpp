#include <stdio.h>
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <limits>
#include <cctype>
#include<Windows.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

void ShowMenu() {
    cout << "\n=== МЕНЮ КЛИЕНТА ===" << endl;
    cout << "1. Узнать количество деталей по наименованию" << endl;
    cout << "2. Просмотреть все детали" << endl;
    cout << "3. Добавить деталь" << endl;
    cout << "4. Редактировать деталь" << endl;
    cout << "5. Удалить деталь" << endl;
    cout << "6. Выход" << endl;
    cout << "Выберите действие: ";
}


bool GetValidInteger(int& value, const string& prompt, int minValue = INT_MIN, int maxValue = INT_MAX) {
    cout << prompt;

    if (!(cin >> value)) {
        cin.clear(); 
        cin.ignore(1000000, '\n'); 
        cout << "Ошибка: введено не число!" << endl;
        return false;
    }

    if (value < minValue || value > maxValue) {
        cout << "Ошибка: число должно быть в диапазоне от " << minValue << " до " << maxValue << endl;
        cin.ignore(1000000, '\n');
        return false;
    }

    cin.ignore(1000000, '\n'); 
    return true;
}


bool ValidateString(const string& str, bool allowEmpty = false) {
    if (!allowEmpty && str.empty()) {
        cout << "Ошибка: строка не может быть пустой!" << endl;
        return false;
    }

    if (str.length() > 50) {
        cout << "Ошибка: строка слишком длинная (максимум 50 символов)!" << endl;
        return false;
    }

    
    for (char c : str) {
        if (c == '|' || c == '\n' || c == '\r') {
            cout << "Ошибка: строка содержит недопустимые символы!" << endl;
            return false;
        }
    }

    return true;
}


bool GetValidString(string& value, const string& prompt, bool allowEmpty = false) {
    cout << prompt;
    getline(cin, value);
    return ValidateString(value, allowEmpty);
}


bool ConfirmAction(const string& message) {
    cout << message << " (y/n): ";
    string answer;
    getline(cin, answer);

    if (answer.empty()) return false;

    char first = tolower(answer[0]);
    return (first == 'y' || first == 'д'); 
}


void ShowNetworkError(const string& operation) {
    int errorCode = WSAGetLastError();
    cout << "Ошибка " << operation << ". Код ошибки: " << errorCode << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    WORD wVersionRequested;
    WSADATA wsaData;
    int err;

    wVersionRequested = MAKEWORD(2, 2);
    err = WSAStartup(wVersionRequested, &wsaData);
    if (err != 0) {
        cout << "Ошибка инициализации WSA. Код ошибки: " << err << endl;
        return 1;
    }

    cout << "=== Клиент системы учета деталей ===" << endl;
    cout << "Подключение к серверу: 127.0.0.1:1280" << endl;

    while (true) {
        SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
        if (s == INVALID_SOCKET) {
            ShowNetworkError("создания сокета");
            break;
        }

        
        DWORD timeout = 5000; 
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (char*)&timeout, sizeof(timeout));

        sockaddr_in dest_addr;
        dest_addr.sin_family = AF_INET;
        dest_addr.sin_port = htons(1280);

        if (inet_pton(AF_INET, "127.0.0.1", &dest_addr.sin_addr) <= 0) {
            cout << "Ошибка: неверный IP-адрес" << endl;
            closesocket(s);
            break;
        }

        if (connect(s, (sockaddr*)&dest_addr, sizeof(dest_addr)) == SOCKET_ERROR) {
            ShowNetworkError("подключения к серверу");
            cout << "Убедитесь, что сервер запущен на порту 1280." << endl;
            closesocket(s);
            system("pause");
            break;
        }

        ShowMenu();

        int choice;
        if (!GetValidInteger(choice, "", 1, 6)) {
            cout << "Неверный выбор! Попробуйте снова." << endl;
            closesocket(s);
            continue;
        }

        string command;
        char buf[1024];
        bool shouldSend = true;

        switch (choice) {
        case 1: {
            
            string name;
            if (!GetValidString(name, "Введите наименование детали: ")) {
                shouldSend = false;
                break;
            }

            command = "QUERY:" + name;
            break;
        }
        case 2: {
            
            command = "VIEW";
            break;
        }
        case 3: {
            
            string name;
            int quantity, workshop;

            if (!GetValidString(name, "Введите наименование детали: ")) {
                shouldSend = false;
                break;
            }

            if (!GetValidInteger(quantity, "Введите количество (1-10000): ", 1, 10000)) {
                shouldSend = false;
                break;
            }

            if (!GetValidInteger(workshop, "Введите номер цеха (1-100): ", 1, 100)) {
                shouldSend = false;
                break;
            }

            if (!ConfirmAction("Добавить деталь?")) {
                cout << "Операция отменена." << endl;
                shouldSend = false;
                break;
            }

            command = "ADD:" + name + "|" + to_string(quantity) + "|" + to_string(workshop);
            break;
        }
        case 4: {
            
            int index, quantity, workshop;
            string name;

            if (!GetValidInteger(index, "Введите номер детали для редактирования (1-100): ", 1, 100)) {
                shouldSend = false;
                break;
            }

            if (!GetValidString(name, "Введите новое наименование: ")) {
                shouldSend = false;
                break;
            }

            if (!GetValidInteger(quantity, "Введите новое количество (1-10000): ", 1, 10000)) {
                shouldSend = false;
                break;
            }

            if (!GetValidInteger(workshop, "Введите новый номер цеха (1-100): ", 1, 100)) {
                shouldSend = false;
                break;
            }

            if (!ConfirmAction("Редактировать деталь?")) {
                cout << "Операция отменена." << endl;
                shouldSend = false;
                break;
            }

            command = "EDIT:" + to_string(index) + "|" + name + "|" +
                to_string(quantity) + "|" + to_string(workshop);
            break;
        }
        case 5: {
            
            int index;

            if (!GetValidInteger(index, "Введите номер детали для удаления (1-100): ", 1, 100)) {
                shouldSend = false;
                break;
            }

            if (!ConfirmAction("Вы уверены, что хотите удалить деталь?")) {
                cout << "Операция отменена." << endl;
                shouldSend = false;
                break;
            }

            command = "DELETE:" + to_string(index);
            break;
        }
        case 6: {
            
            command = "EXIT";
            send(s, command.c_str(), command.length(), 0);
            closesocket(s);
            cout << "Отключение от сервера..." << endl;
            WSACleanup();
            return 0;
        }
        default: {
            cout << "Неверный выбор!" << endl;
            closesocket(s);
            shouldSend = false;
            continue;
        }
        }

        if (!shouldSend) {
            closesocket(s);
            cout << "\nНажмите Enter для продолжения...";
            cin.get();
            continue;
        }

        
        int bytesSent = send(s, command.c_str(), command.length(), 0);
        if (bytesSent == SOCKET_ERROR) {
            ShowNetworkError("отправки данных");
            closesocket(s);
            continue;
        }

        
        int bytesReceived = recv(s, buf, sizeof(buf) - 1, 0);
        if (bytesReceived > 0) {
            buf[bytesReceived] = '\0';
            cout << "\n=== Ответ сервера ===" << endl;
            cout << buf << endl;
        }
        else if (bytesReceived == 0) {
            cout << "Сервер закрыл соединение." << endl;
        }
        else {
            ShowNetworkError("получения данных");
        }

        closesocket(s);

        cout << "\nНажмите Enter для продолжения...";
        cin.get();
    }

    WSACleanup();
    return 0;
}