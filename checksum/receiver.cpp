#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

using namespace std;

// Generator polynomial: 1100000001111 (13 bits)
string generator = "1100000001111";

/**
 * b. Performs modulo-2 division.
 */
string modulo2Division(string data, string gen) {
    int genLen = gen.length();
    int dataLen = data.length();
    for (int i = 0; i <= dataLen - genLen; ++i) {
        if (data[i] == '1') {
            for (int j = 0; j < genLen; ++j) {
                data[i + j] = (data[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }
    return data.substr(dataLen - (genLen - 1));
}

int main() {
    // 1. --- Socket Setup ---
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);
    cout << "[Receiver] Waiting for sender..." << endl;

    int clientSocket = accept(serverSocket, nullptr, nullptr);
    cout << "[Receiver] Sender connected." << endl;

    // 2. --- Receive Data ---
    // 812 bits + 1 null char = 813. We use 1024 for safety.
    char buffer[1024];
    recv(clientSocket, buffer, 1024, 0);
    string receivedFrame(buffer);
    cout << "[Receiver] " << receivedFrame.length() << "-bit frame received." << endl;

    // 3. --- Error Inducing Logic ---
    // (Demonstrate part ii)
    char choice;
    cout << "Induce an error? (y/n): ";
    cin >> choice;

    if (choice == 'y') {
        // Flip the 10th bit
        receivedFrame[10] = (receivedFrame[10] == '0') ? '1' : '0';
        cout << "[Receiver] *** ERROR SIMULATED at bit 10 ***" << endl;
    }

    // 4. --- Receiver's CRC Check ---
    string remainder = modulo2Division(receivedFrame, generator);
    cout << "[Receiver] Calculated remainder: " << remainder << endl;

    // Check if the remainder is all zeros
    bool error = false;
    for (char c : remainder) {
        if (c == '1') {
            error = true;
            break;
        }
    }

    // 5. --- Final Report ---
    if (error) {
        cout << "Status: REJECTED. Error detected." << endl;
    } else {
        cout << "Status: ACCEPTED. No error detected." << endl;
    }

    close(clientSocket);
    close(serverSocket);
    return 0;
}