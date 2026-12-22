#pragma once
#include <iostream>
#include <string>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <csignal>
using SOCKET = int;
const int INVALID_SOCKET = -1;
inline void closesocket(int s) { close(s); }
#endif

const int PORT = 8080;

bool startNetwork() {
#ifdef _WIN32
    WSADATA data;
    return WSAStartup(MAKEWORD(2, 2), &data) == 0;
#else
    std::signal(SIGPIPE, SIG_IGN);
    return true;
#endif
}

void stopNetwork() {
#ifdef _WIN32
    WSACleanup();
#endif
}

void setTimeout(SOCKET s) {
#ifdef _WIN32
    DWORD timeout = 15000;
#else
    timeval timeout = {15, 0};
#endif
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
}

// TCP может отправить строку по частям.
bool sendAll(SOCKET s, const std::string& text) {
    int sent = 0;
    int size = static_cast<int>(text.size());
    while (sent < size) {
        int n = send(s, text.c_str() + sent, size - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}
