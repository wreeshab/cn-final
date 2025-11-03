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
 * a. Converts a string of characters into a binary string.
 */
string textToBinary(string s) {
    string bin = "";
    for (char c : s) {
        // Loop 8 times for 8 bits
        for (int i = 7; i >= 0; --i) {
            bin += ((c >> i) & 1) ? '1' : '0';
        }
    }
    return bin;
}

/**
 * b. Performs modulo-2 division.
 */
string modulo2Division(string data, string gen) {
    int genLen = gen.length();
    int dataLen = data.length();

    // Loop through the data
    for (int i = 0; i <= dataLen - genLen; ++i) {
        // If the first bit is '1', perform XOR
        if (data[i] == '1') {
            for (int j = 0; j < genLen; ++j) {
                // XOR operation: '1' if different, '0' if same
                data[i + j] = (data[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }
    // The remainder is the last (genLen - 1) bits
    return data.substr(dataLen - (genLen - 1));
}

int main() {
    // 1. --- Prepare Data (100 bytes) ---
    // A 100-byte string to simulate the 100-byte packet
    string data = "This is a 100-byte test packet for the CRC-12 program. We need to fill it up to hit 100 chars... Done.";

    // a. Convert to binary form
    string binaryData = textToBinary(data);
    
    // 2. --- Sender's CRC Calculation ---
    // Append 12 zero bits (CRC-12)
    string dividend = binaryData + "000000000000";

    // b. Perform modulo-2 division
    string crcChecksum = modulo2Division(dividend, generator);
    
    // c. Append the CRC checksum to the original data
    string transmittedFrame = binaryData + crcChecksum;

    cout << "[Sender] Data (100 bytes) converted to " << binaryData.length() << " bits." << endl;
    cout << "[Sender] Calculated CRC-12: " << crcChecksum << endl;
    cout << "[Sender] Transmitting " << transmittedFrame.length() << "-bit frame..." << endl;

    // 3. --- Socket Programming ---
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    connect(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    // Send the 812-bit frame as a string
    send(sock, transmittedFrame.c_str(), transmittedFrame.length() + 1, 0);

    close(sock);
    return 0;
}