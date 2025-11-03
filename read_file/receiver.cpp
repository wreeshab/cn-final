#include <iostream>
#include <string>
#include <cstring>
#include <fstream> // For file I/O
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

using namespace std;

const int BUFFER_SIZE = 1024;

// Packet structure (must match sender)
struct Packet {
    int seqNum;
    int dataSize;
    char data[BUFFER_SIZE];
};

// Acknowledgment structure (must match sender)
struct Ack {
    int expectedSeqNum;
};

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    // Bind to port 8080
    sockaddr_in myAddr;
    myAddr.sin_family = AF_INET;
    myAddr.sin_port = htons(8080);
    myAddr.sin_addr.s_addr = INADDR_ANY;
    bind(sock, (struct sockaddr*)&myAddr, sizeof(myAddr));
    
    // 2. Open the file to write
    const char* filename = "received_file.txt";
    ofstream file(filename, ios::binary);
    if (!file) {
        cout << "Error: Could not create file " << filename << endl;
        close(sock);
        return 1;
    }
    
    cout << "[Receiver] Waiting for file..." << endl;
    int expectedSeqNum = 0;

    // 3. Loop to receive packets
    while (true) {
        Packet pkt;
        sockaddr_in senderAddr;
        socklen_t senderLen = sizeof(senderAddr);

        recvfrom(sock, &pkt, sizeof(pkt), 0, (struct sockaddr*)&senderAddr, &senderLen);
        cout << "[Receiver] pArr: Received packet with seqNum " << pkt.seqNum << endl;

        // 4. Check for End-of-File packet
        if (pkt.dataSize == 0) {
            cout << "[Receiver] End-of-File packet received." << endl;
            
            // Send final ACK
            Ack ack;
            ack.expectedSeqNum = (pkt.seqNum + 1) % 2;
            sendto(sock, &ack, sizeof(ack), 0, (struct sockaddr*)&senderAddr, senderLen);
            break; // Exit the loop
        }

        // 5. Check if it's the expected packet
        if (pkt.seqNum == expectedSeqNum) {
            cout << "[Receiver]   > Good packet. Writing " << pkt.dataSize << " bytes." << endl;
            
            // Write the data from the buffer to the file
            file.write(pkt.data, pkt.dataSize);

            // Send ACK for the *next* packet
            Ack ack;
            ack.expectedSeqNum = (expectedSeqNum + 1) % 2;
            sendto(sock, &ack, sizeof(ack), 0, (struct sockaddr*)&senderAddr, senderLen);

            expectedSeqNum = (expectedSeqNum + 1) % 2;
        } else {
            // It's a duplicate
            cout << "[Receiver]   > Duplicate packet. Discarding." << endl;
            
            // Re-send the *last* ACK (what we are *still* expecting)
            Ack ack;
            ack.expectedSeqNum = expectedSeqNum;
            sendto(sock, &ack, sizeof(ack), 0, (struct sockaddr*)&senderAddr, senderLen);
        }
    }

    file.close();
    close(sock);
    cout << "[Receiver] File transfer complete. Saved as " << filename << endl;
    return 0;
}