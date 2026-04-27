#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>

#pragma comment(lib, "Ws2_32.lib")

using namespace std;

#define PORT 8888
#define BUFFER_SIZE 1024

class CurrencyClient {
private:
    SOCKET clientSocket;

public:
    void connectToServer() {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);

        clientSocket = socket(AF_INET, SOCK_STREAM, 0);

        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(PORT);
        inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

        connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

        cout << "Connected to server\n";
    }

    void run() {
        string input;
        char buffer[BUFFER_SIZE];

        while (true) {
            cout << "Enter currencies (USD EUR) or EXIT: ";
            getline(cin, input);

            send(clientSocket, input.c_str(), input.size(), 0);

            if (input == "EXIT") break;

            ZeroMemory(buffer, BUFFER_SIZE);
            recv(clientSocket, buffer, BUFFER_SIZE, 0);

            cout << "Rate: " << buffer << endl;
        }

        closesocket(clientSocket);
    }
};

int main() {
    CurrencyClient client;
    client.connectToServer();
    client.run();
}
