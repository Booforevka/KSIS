#include <stdio.h>
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

#pragma comment(lib, "ws2_32.lib")


struct Detail {
    string name;
    int quantity;
    int workshop;
};


vector<Detail> details;
CRITICAL_SECTION cs; 


void InitializeDetails() {
    details.push_back({ "Болт", 150, 1 });
    details.push_back({ "Гайка", 200, 1 });
    details.push_back({ "Шайба", 300, 2 });
    details.push_back({ "Болт", 100, 3 });
    details.push_back({ "Винт", 180, 2 });
    details.push_back({ "Шпилька", 90, 4 });
    details.push_back({ "Гайка", 120, 3 });
    details.push_back({ "Втулка", 75, 4 });
}


int GetTotalQuantity(const string& name) {
    int total = 0;
    EnterCriticalSection(&cs);
    for (const auto& detail : details) {
        if (detail.name == name) {
            total += detail.quantity;
        }
    }
    LeaveCriticalSection(&cs);
    return total;
}


string ViewAllDetails() {
    string result = "=== Список всех деталей ===\n";
    EnterCriticalSection(&cs);
    for (size_t i = 0; i < details.size(); i++) {
        result += to_string(i + 1) + ". " + details[i].name +
            " | Количество: " + to_string(details[i].quantity) +
            " | Цех: " + to_string(details[i].workshop) + "\n";
    }
    LeaveCriticalSection(&cs);
    return result;
}


string AddDetail(const string& name, int quantity, int workshop) {
    EnterCriticalSection(&cs);
    details.push_back({ name, quantity, workshop });
    LeaveCriticalSection(&cs);
    return "Деталь успешно добавлена";
}


string EditDetail(int index, const string& name, int quantity, int workshop) {
    EnterCriticalSection(&cs);
    if (index >= 0 && index < details.size()) {
        details[index].name = name;
        details[index].quantity = quantity;
        details[index].workshop = workshop;
        LeaveCriticalSection(&cs);
        return "Деталь успешно отредактирована";
    }
    LeaveCriticalSection(&cs);
    return "Ошибка: неверный индекс детали";
}


string DeleteDetail(int index) {
    EnterCriticalSection(&cs);
    if (index >= 0 && index < details.size()) {
        details.erase(details.begin() + index);
        LeaveCriticalSection(&cs);
        return "Деталь успешно удалена";
    }
    LeaveCriticalSection(&cs);
    return "Ошибка: неверный индекс детали";
}


bool ValidateString(const string& str) {
    if (str.empty() || str.length() > 50) {
        return false;
    }
    return true;
}


bool ValidateNumber(int num, int min, int max) {
    return (num >= min && num <= max);
}


string ProcessCommand(const string& command) {
    try {
        if (command.substr(0, 6) == "QUERY:") {
            string name = command.substr(6);
            if (!ValidateString(name)) {
                return "Ошибка: некорректное наименование детали";
            }
            int total = GetTotalQuantity(name);
            return "Общее количество деталей '" + name + "': " + to_string(total);
        }
        else if (command == "VIEW") {
            return ViewAllDetails();
        }
        else if (command.substr(0, 4) == "ADD:") {
            
            string data = command.substr(4);
            size_t pos1 = data.find('|');
            size_t pos2 = data.find('|', pos1 + 1);

            if (pos1 == string::npos || pos2 == string::npos) {
                return "Ошибка: неверный формат команды ADD";
            }

            string name = data.substr(0, pos1);
            if (!ValidateString(name)) {
                return "Ошибка: некорректное наименование детали";
            }

            int quantity = atoi(data.substr(pos1 + 1, pos2 - pos1 - 1).c_str());
            int workshop = atoi(data.substr(pos2 + 1).c_str());

            if (!ValidateNumber(quantity, 1, 10000)) {
                return "Ошибка: количество должно быть от 1 до 10000";
            }
            if (!ValidateNumber(workshop, 1, 100)) {
                return "Ошибка: номер цеха должен быть от 1 до 100";
            }

            return AddDetail(name, quantity, workshop);
        }
        else if (command.substr(0, 5) == "EDIT:") {
            
            string data = command.substr(5);
            size_t pos1 = data.find('|');
            size_t pos2 = data.find('|', pos1 + 1);
            size_t pos3 = data.find('|', pos2 + 1);

            if (pos1 == string::npos || pos2 == string::npos || pos3 == string::npos) {
                return "Ошибка: неверный формат команды EDIT";
            }

            int index = atoi(data.substr(0, pos1).c_str()) - 1;
            string name = data.substr(pos1 + 1, pos2 - pos1 - 1);
            int quantity = atoi(data.substr(pos2 + 1, pos3 - pos2 - 1).c_str());
            int workshop = atoi(data.substr(pos3 + 1).c_str());

            if (!ValidateString(name)) {
                return "Ошибка: некорректное наименование детали";
            }
            if (!ValidateNumber(quantity, 1, 10000)) {
                return "Ошибка: количество должно быть от 1 до 10000";
            }
            if (!ValidateNumber(workshop, 1, 100)) {
                return "Ошибка: номер цеха должен быть от 1 до 100";
            }

            return EditDetail(index, name, quantity, workshop);
        }
        else if (command.substr(0, 7) == "DELETE:") {
            // Формат: DELETE:index
            int index = atoi(command.substr(7).c_str()) - 1;
            return DeleteDetail(index);
        }
        else {
            return "Неизвестная команда";
        }
    }
    catch (const exception& e) {
        return string("Ошибка обработки команды: ") + e.what();
    }
    catch (...) {
        return "Неизвестная ошибка обработки команды";
    }
}
int numcl = 0;


DWORD WINAPI ThreadFunc(LPVOID client_socket) {
    SOCKET s2 = ((SOCKET*)client_socket)[0];
    char buf[1024];

    while (true) {
        int bytesReceived = recv(s2, buf, sizeof(buf) - 1, 0);
        if (bytesReceived <= 0) {
            break;
        }

        buf[bytesReceived] = '\0';

        
        string command(buf);
        command.erase(remove(command.begin(), command.end(), '\n'), command.end());
        command.erase(remove(command.begin(), command.end(), '\r'), command.end());

        if (command == "EXIT") {
            break;
        }

        cout << "Получена команда: " << command << endl;

        string response = ProcessCommand(command);
        send(s2, response.c_str(), response.length(), 0);
    }

    closesocket(s2);
    cout << "Клиент отключился" << endl;
    numcl--;
    return 0;
}



void print() {
    if (numcl)
        printf("%d клиент(ов) подключено\n", numcl);
    else
        printf("Нет подключенных клиентов\n");
}

int main() {
    setlocale(LC_ALL, "Russian");

    
    InitializeCriticalSection(&cs);

    
    InitializeDetails();

    WORD wVersionRequested;
    WSADATA wsaData;
    int err;

    wVersionRequested = MAKEWORD(2, 2);
    err = WSAStartup(wVersionRequested, &wsaData);
    if (err != 0) {
        cout << "Ошибка инициализации WSA" << endl;
        return 1;
    }

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) {
        cout << "Ошибка создания сокета" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in local_addr;
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(1280);
    local_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(s, (sockaddr*)&local_addr, sizeof(local_addr)) == SOCKET_ERROR) {
        cout << "Ошибка привязки сокета" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    if (listen(s, 5) == SOCKET_ERROR) {
        cout << "Ошибка перевода сокета в режим прослушивания" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout << "=== Сервер запущен и ожидает подключений ===" << endl;
    cout << "Порт: 1280" << endl << endl;

    SOCKET client_socket;
    sockaddr_in client_addr;
    int client_addr_size = sizeof(client_addr);

    while ((client_socket = accept(s, (sockaddr*)&client_addr, &client_addr_size))) {
        numcl++;
        print();

        DWORD thID;
        CreateThread(NULL, 0, ThreadFunc, &client_socket, 0, &thID);
    }

    DeleteCriticalSection(&cs);
    closesocket(s);
    WSACleanup();

    return 0;
}