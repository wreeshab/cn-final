#include <bits/stdc++.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

int main()
{
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    char buffer[1024];
    string msg = "hello server";

    socklen_t serLen = sizeof(serverAddr);
    sendto(sock , msg.c_str(), msg.size(), 0 , (struct sockaddr*)&serverAddr,serLen  );


    int n = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                     (struct sockaddr*)&serverAddr, &serLen);
    cout<< n << endl;
    buffer[n] = '\0';

    cout<< buffer<<endl;
    return 0;

}