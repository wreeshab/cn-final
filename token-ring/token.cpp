#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <thread> // For sleep
#include <chrono> // For sleep

using namespace std;

// Represents a file to be sent
struct File {
    string fileName;
    string data;
    int destination; // Destination station ID
};

// Represents the single item circulating the ring
// Can be EITHER a token OR a data frame
struct Frame {
    bool isToken;      // True if this is a token, false if it's a data frame
    int source;        // Sending station
    int dest;          // Destination station
    string fileName;
    string data;
    bool A_bit;        // Address Recognized
    bool C_bit;        // Frame Copied

    // Constructor for a free token
    Frame() : isToken(true), source(-1), dest(-1), A_bit(false), C_bit(false) {}
};

// Represents a workstation on the ring
struct Station {
    int id;
    queue<File> buffer; // Outgoing files
};

/**
 * Main simulation logic for a station processing the received frame.
 * The frame is passed by reference and modified according to the rules.
 */
void processFrame(Station& station, Frame& frame, int& totalFilesSent) {
    if (frame.isToken) {
        // --- (iv) Station receives the token ---
        cout << "Station " << station.id << " received the token." << endl;

        if (station.buffer.empty()) {
            // (iv-b) No files, pass the token
            cout << "  > Station " << station.id << " has no files, passing token." << endl;
        } else {
            // (iv-a) Has files, send one file
            File fileToSend = station.buffer.front();
            station.buffer.pop();

            // (vi-b) Print send message
            cout << "  > Station " << station.id << " is sending file '" << fileToSend.fileName
                 << "' to Station " << fileToSend.destination << "." << endl;

            // Convert the token into a data frame
            frame.isToken = false;
            frame.source = station.id;
            frame.dest = fileToSend.destination;
            frame.fileName = fileToSend.fileName;
            frame.data = fileToSend.data;
            frame.A_bit = false;
            frame.C_bit = false;
        }
    } else {
        // --- (v) Station receives a data frame ---
        if (station.id == frame.source) {
            // --- Frame has returned to its sender ---
            cout << "Station " << station.id << " received its own packet back." << endl;
            
            // Check A and C bits for delivery confirmation
            if (frame.A_bit && frame.C_bit) {
                cout << "  > Success: Station " << frame.dest << " received the file." << endl;
            } else if (frame.A_bit) {
                cout << "  > Error: Station " << frame.dest << " recognized address but did not copy (C=0)." << endl;
            } else {
                cout << "  > Error: Station " << frame.dest << " not found or inactive (A=0)." << endl;
            }

            // Sender removes the frame and regenerates the token
            frame = Frame(); // Reset to a new, free token
            cout << "  > Station " << station.id << " regenerates and passes the token." << endl;
            totalFilesSent++; // Increment the count of successfully sent files

        } else if (station.id == frame.dest) {
            // --- Frame is for this station ---
            cout << "Station " << station.id << " received file '" << frame.fileName
                 << "' from Station " << frame.source << "." << endl;

            // (v) "consumes the packet" (simulated by reading)
            // and sets A, C bits
            frame.A_bit = true;
            frame.C_bit = true;
            cout << "  > Station " << station.id << " consumes file and forwards packet (A=1, C=1)." << endl;

        } else {
            // --- Frame is not for this station, just forward it ---
            cout << "Station " << station.id << " forwards packet from "
                 << frame.source << " to " << frame.dest << "." << endl;
        }
    }
}

int main() {
    int n; // Number of stations
    cout << "Enter the number of stations (min 4): ";
    cin >> n;

    if (n < 4) {
        cout << "Number of stations must be 4 or more." << endl;
        return 1;
    }

    vector<Station> stations(n);
    int totalFilesToSend = 0;

    // --- Initialize stations and their file buffers ---
    for (int i = 0; i < n; ++i) {
        stations[i].id = i;
    }

    // (vii) We will run until all files are transferred.
    // Let's create a demo scenario:
    if (n >= 4) {
        stations[0].buffer.push({"Report.txt", "Data...", 2});
        stations[1].buffer.push({"Memo.doc", "Data...", 3});
        stations[0].buffer.push({"Config.ini", "Data...", 3});
        totalFilesToSend = 3;
    }

    cout << "\n--- Token Ring Simulation Starting ---" << endl;
    cout << "Total stations: " << n << endl;
    cout << "Total files to send: " << totalFilesToSend << endl;

    Frame ring; // The one and only circulating frame, starts as a token
    int currentStationId = 0;
    int totalFilesSent = 0;

    // (vii) Run simulation until all files are transferred
    while (totalFilesSent < totalFilesToSend) {
        cout << "\n--- At Station " << currentStationId << " ---" << endl;
        
        Station& currentStation = stations[currentStationId];
        processFrame(currentStation, ring, totalFilesSent);

        // Move to the next station in the ring
        currentStationId = (currentStationId + 1) % n;

        // Pause for a moment to make the simulation readable
        this_thread::sleep_for(chrono::milliseconds(800));
    }

    cout << "\n--- All files have been transferred. Simulation Complete. ---" << endl;

    return 0;
}