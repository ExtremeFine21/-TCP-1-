#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <ctime>

#pragma comment(lib, "Ws2_32.lib")

using namespace std;

#define PORT 8888
#define BUFFER_SIZE 1024

class Logger {
private:
    ofstream file;

public:
    Logger() {
        file.open("server_log.txt", ios::app);
    }

    string getTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        return string(dt);
    }

    void log(string msg) {
        file << "[" << getTime() << "] " << msg << endl;
    }
};

class CurrencyServer {
private:
    SOCKET serverSocket;
    map<string, double> rates;
    Logger logger;

public:
    CurrencyServer() {
        rates["USD_EUR"] = 0.86;
        rates["EUR_USD"] = 1.16;
        rates["USD_UAH"] = 40.0;
        rates["UAH_USD"] = 0.025;
    }

    void init() {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);

        serverSocket = socket(AF_INET, SOCK_STREAM, 0);

        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(PORT);
        serverAddr.sin_addr.s_addr = INADDR_ANY;

        bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
        listen(serverSocket, SOMAXCONN);

        cout << "Server started...\n";
    }

    string getRate(string from, string to) {
        string key = from + "_" + to;
        if (rates.count(key))
            return to_string(rates[key]);
        return "Rate not found";
    }

    void handleClient(SOCKET clientSocket, sockaddr_in clientAddr) {
        char buffer[BUFFER_SIZE];
        string clientIP = inet_ntoa(clientAddr.sin_addr);
        int clientPort = ntohs(clientAddr.sin_port);

        logger.log("Client connected: " + clientIP + ":" + to_string(clientPort));

        while (true) {
            ZeroMemory(buffer, BUFFER_SIZE);

            int bytes = recv(clientSocket, buffer, BUFFER_SIZE, 0);
            if (bytes <= 0) break;

            string request(buffer);

            if (request == "EXIT") break;

            string from, to;
            sscanf_s(request.c_str(), "%s %s", buffer, BUFFER_SIZE, buffer + 10, BUFFER_SIZE);

            from = string(buffer);
            to = string(buffer + 10);

            string result = getRate(from, to);

            logger.log("Request: " + request + " -> " + result);

            send(clientSocket, result.c_str(), result.size(), 0);
        }

        logger.log("Client disconnected: " + clientIP + ":" + to_string(clientPort));
        closesocket(clientSocket);
    }

    void run() {
        while (true) {
            sockaddr_in clientAddr;
            int size = sizeof(clientAddr);

            SOCKET clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &size);

            handleClient(clientSocket, clientAddr);
        }
    }
};

int main() {
    CurrencyServer server;
    server.init();
    server.run();
}
