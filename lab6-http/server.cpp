#include "network.h"
using namespace std;

void handleClient(SOCKET client) {
    setTimeout(client);
    string request;
    char buffer[1024];

    // Пустая строка завершает заголовки запроса.
    while (request.find("\r\n\r\n") == string::npos) {
        int n = recv(client, buffer, sizeof(buffer), 0);
        if (n <= 0) return;
        request.append(buffer, n);
        if (request.size() > 16384) return;
    }

    cout << request.substr(0, request.find("\r\n")) << endl;

    string status = "200 OK";
    string body = "<!doctype html><html><head><title>Project 3</title></head>\r\n"
                  "<body><h1>HTTP server works!</h1>\r\n"
                  "<p>Response from the C++ server.</p></body></html>\r\n";

    if (request.substr(0, 4) != "GET ") {
        status = "405 Method Not Allowed";
        body = "<h1>Use GET</h1>";
    }

    string response = "HTTP/1.1 " + status + "\r\n";
    if (status != "200 OK") response += "Allow: GET\r\n";
    response += "Content-Type: text/html; charset=utf-8\r\n";
    response += "Content-Length: " + to_string(body.size()) + "\r\n";
    response += "Connection: close\r\n\r\n";
    response += body;

    if (!sendAll(client, response)) cerr << "Send failed\n";
}

int main() {
    if (!startNetwork()) return 1;

    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (server == INVALID_SOCKET ||
        ::bind(server, (sockaddr*)&address, sizeof(address)) != 0 ||
        listen(server, SOMAXCONN) != 0) {
        cerr << "Cannot start server. Check port " << PORT << endl;
        if (server != INVALID_SOCKET) closesocket(server);
        stopNetwork();
        return 1;
    }

    cout << "Server: http://127.0.0.1:" << PORT << "/" << endl;
    while (true) {
        SOCKET client = accept(server, nullptr, nullptr);
        if (client == INVALID_SOCKET) break;
        handleClient(client);
        closesocket(client);
    }

    closesocket(server);
    stopNetwork();
    return 0;
}
