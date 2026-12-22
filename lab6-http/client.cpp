#include "network.h"
using namespace std;

SOCKET connectTo(const string& host, const string& port) {
    addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* addresses = nullptr;

    // Получаем IP-адреса по имени сайта.
    if (getaddrinfo(host.c_str(), port.c_str(), &hints, &addresses) != 0)
        return INVALID_SOCKET;

    SOCKET s = INVALID_SOCKET;
    for (addrinfo* p = addresses; p != nullptr; p = p->ai_next) {
        s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (s == INVALID_SOCKET) continue;
        if (connect(s, p->ai_addr, static_cast<int>(p->ai_addrlen)) == 0) break;
        closesocket(s);
        s = INVALID_SOCKET;
    }

    freeaddrinfo(addresses);
    return s;
}

int main(int argc, char* argv[]) {
    cout << "1 - Local server (127.0.0.1:" << PORT << ")\n";
    cout << "2 - Website (example.com:80)\nChoice: ";
    int choice;
    if (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cerr << "Enter 1 or 2\n";
        return 1;
    }

    string host = choice == 1 ? "127.0.0.1" : "example.com";
    string port = choice == 1 ? to_string(PORT) : "80";
    string hostHeader = choice == 1 ? host + ":" + port : host;
    string path = "/";

    // Необязательные аргументы для сети с HTTP-прокси.
    if (choice == 2 && argc == 3) {
        path = "http://" + host + "/";
        host = argv[1];
        port = argv[2];
    }

    if (!startNetwork()) return 1;
    SOCKET s = connectTo(host, port);
    if (s == INVALID_SOCKET) {
        cerr << "Cannot connect to " << host << ":" << port << endl;
        stopNetwork();
        return 1;
    }

    setTimeout(s);
    string request = "GET " + path + " HTTP/1.1\r\n";
    request += "Host: " + hostHeader + "\r\n";
    request += "Connection: close\r\n\r\n";
    cout << "\n" << request;

    bool ok = sendAll(s, request);
    if (ok) {
        char buffer[4096];
        int n;
        int total = 0;
        while ((n = recv(s, buffer, sizeof(buffer), 0)) > 0) {
            cout.write(buffer, n);
            total += n;
        }
        ok = n == 0 && total > 0;
    }

    if (!ok) cerr << "HTTP exchange failed\n";
    cout << endl;
    closesocket(s);
    stopNetwork();
    return ok ? 0 : 1;
}
