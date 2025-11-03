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

// Packet structure with data size
struct Packet {
    int seqNum;
    int dataSize; // How much data is *actually* in the buffer
    char data[BUFFER_SIZE];
};

// Acknowledgment structure
struct Ack {
    int expectedSeqNum;
};

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    // 1. Set up the 2-second timeout (T-Out)
    struct timeval timeout;
    timeout.tv_sec = 2;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    // Receiver's address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);
    
    // 2. Open the file to read
    const char* filename = "my_file_to_send.txt"; // Make sure this file exists
    ifstream file(filename, ios::binary);
    if (!file) {
        cout << "Error: Could not open file " << filename << endl;
        close(sock);
        return 1;
    }

    int currentSeqNum = 0;
    char fileBuffer[BUFFER_SIZE];

    // 3. Read the file in chunks
    while (file.read(fileBuffer, BUFFER_SIZE) || file.gcount() > 0) {
        Packet pkt;
        pkt.seqNum = currentSeqNum;
        pkt.dataSize = file.gcount(); // gcount() gets the number of bytes *actually* read
        memcpy(pkt.data, fileBuffer, pkt.dataSize);

        // Stop-and-Wait loop for this packet
        while (true) {
            cout << "[Sender] Sending Packet " << currentSeqNum << " (" << pkt.dataSize << " bytes)" << endl;
            sendto(sock, &pkt, sizeof(pkt), 0, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

            Ack ack;
            sockaddr_in fromAddr;
            socklen_t fromLen = sizeof(fromAddr);

            int bytesRecv = recvfrom(sock, &ack, sizeof(ack), 0, (struct sockaddr*)&fromAddr, &fromLen);

            if (bytesRecv < 0) {
                cout << "[Sender] T-Out: Timeout! Resending Packet " << currentSeqNum << endl;
                continue; // Resend
            }
            
            if (ack.expectedSeqNum == (currentSeqNum + 1) % 2) {
                cout << "[Sender] aArr: Received ACK for Packet " << currentSeqNum << endl;
                currentSeqNum = (currentSeqNum + 1) % 2;
                break; // Got correct ACK, send next chunk
            }
        }
    }
    
    file.close();

    // 4. Send the "End of File" packet
    // Send a packet with dataSize = 0
    Packet eofPkt;
    eofPkt.seqNum = currentSeqNum;
    eofPkt.dataSize = 0;

    cout << "[Sender] Sending End-of-File packet..." << endl;
    while (true) {
        sendto(sock, &eofPkt, sizeof(eofPkt), 0, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
        
        Ack ack;
        sockaddr_in fromAddr;
        socklen_t fromLen = sizeof(fromAddr);
        int bytesRecv = recvfrom(sock, &ack, sizeof(ack), 0, (struct sockaddr*)&fromAddr, &fromLen);

        if (bytesRecv < 0) {
            cout << "[Sender] T-Out: Resending EOF packet..." << endl;
            continue;
        }
        if (ack.expectedSeqNum == (currentSeqNum + 1) % 2) {
            cout << "[Sender] Final ACK received. Transfer complete." << endl;
            break;
        }
    }

    close(sock);
    return 0;
}