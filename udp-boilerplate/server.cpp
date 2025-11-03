#include<bits/stdc++.h>
#include<arpa/inet.h>
#include<unistd.h>

using namespace std;


int main (){
    int sock = socket(AF_INET , SOCK_DGRAM , 0);

    sockaddr_in serverAddr {};
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);

    bind(sock , (struct sockaddr*)& serverAddr , sizeof(serverAddr));

    cout<< "udp server up and running" << endl;

    sockaddr_in clientAddr{};
    socklen_t clientLen = sizeof(clientAddr);
    char buffer[1024];

    while(1){
        int n = recvfrom(sock , &buffer, sizeof(buffer) - 1, 0 , (struct sockaddr*)& clientAddr, &clientLen );
        buffer[n] = '\0';
        cout<< "here is what was received " << buffer << endl;


        char* msg = "hey client, received your message";
        sendto(sock , msg, strlen(msg) , 0, (struct sockaddr*)&clientAddr, clientLen);
    }
}